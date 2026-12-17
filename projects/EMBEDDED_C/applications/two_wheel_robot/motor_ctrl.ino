
#include <SoftwareSerial.h>
#include <stdlib.h>
#include <string.h>

// FIELDLINK LoRa UART
SoftwareSerial lora(2, 3);

// L298N motor connections
const byte IN1 = 5;
const byte IN2 = 6;
const byte IN3 = 7;
const byte IN4 = 8;
const byte ENA = 9;
const byte ENB = 10;

const byte motorSpeed = 180;

// LoRa command parser
char command[32];
byte index = 0;
bool discardingCommand = false;

// Operating state
bool systemReady = true;

// Manual timed movement
bool motorsRunning = false;
unsigned long startTime = 0;
unsigned long runDuration = 0;

// Startup sequence
bool startupActive = false;
byte startupStep = 0;
unsigned long stepStart = 0;

void stopMotors() {
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    motorsRunning = false;
}

void driveMotors(bool aForward, bool bForward) {
    digitalWrite(IN1, aForward ? LOW : HIGH);
    digitalWrite(IN2, aForward ? HIGH : LOW);

    digitalWrite(IN3, bForward ? LOW : HIGH);
    digitalWrite(IN4, bForward ? HIGH : LOW);

    analogWrite(ENA, motorSpeed);
    analogWrite(ENB, motorSpeed);
}

// Begin startup sequence without blocking LoRa
void startSequence() {
    stopMotors();

    startupActive = true;
    startupStep = 0;
    stepStart = millis();

    lora.println("STARTUP");
}

// Runs one part of the sequence at a time
void updateStartup() {
    if (!startupActive || !systemReady) {
        return;
    }

    unsigned long elapsed = millis() - stepStart;

    // Initial safety delay: 2 seconds
    if (startupStep == 0) {
        if (elapsed >= 2000) {
            startupStep = 1;
            stepStart = millis();
            driveMotors(true, true);  // Forward
        }
    }

    // Forward for 0.5 seconds
    else if (startupStep == 1) {
        if (elapsed >= 500) {
            startupStep = 2;
            stepStart = millis();
            driveMotors(false, true); // Left
        }
    }

    // Left for 0.5 seconds
    else if (startupStep == 2) {
        if (elapsed >= 500) {
            startupStep = 3;
            stepStart = millis();
            driveMotors(true, false); // Right
        }
    }

    // Right for 0.5 seconds
    else if (startupStep == 3) {
        if (elapsed >= 500) {
            startupStep = 4;
            stepStart = millis();
            driveMotors(false, false); // Reverse
        }
    }

    // Reverse for 0.5 seconds, then stop
    else if (startupStep == 4) {
        if (elapsed >= 500) {
            stopMotors();
            startupActive = false;

            lora.println("STARTUP COMPLETE");
        }
    }
}

void handleCommand() {

    // STOP is always available
    if (strcmp(command, "STOP") == 0) {
        startupActive = false;
        stopMotors();

        lora.println("ACK");
        return;
    }

    // Enter STANDBY
    if (strcmp(command, "SET,STANDBY") == 0) {
        startupActive = false;
        stopMotors();

        systemReady = false;

        lora.println("ACK");
        return;
    }

    // Enter READY
    if (strcmp(command, "SET,READY") == 0) {

        bool wasStandby = !systemReady;
        systemReady = true;

        lora.println("ACK");

        // Run startup only on transition
        if (wasStandby) {
            startSequence();
        }
        return;
    }

    // Existing FIELDLINK heartbeat
    if (strcmp(command, "PING") == 0) {
        lora.println(systemReady ? "PONG" : "PING");
        return;
    }

    // Existing FIELDLINK status
    if (strcmp(command, "STATUS") == 0) {
        lora.println(systemReady ? "READY" : "STANDBY");
        return;
    }

    // Motor commands not permitted in STANDBY
    if (!systemReady) {
        lora.println("ERR");
        return;
    }

    // Wait for startup to finish
    if (startupActive) {
        lora.println("BUSY");
        return;
    }

    // Split direction from duration
    char *space = strchr(command, ' ');

    if (space == NULL) {
        lora.println("ERR");
        return;
    }

    *space = '\0';

    char *end;
    double seconds = strtod(space + 1, &end);

    // Valid duration: 0.1 to 100 seconds
    if (end == space + 1 ||
        *end != '\0' ||
        !(seconds >= 0.1 && seconds <= 100.0)) {

        lora.println("ERR");
        return;
    }

    unsigned long duration =
        (unsigned long)(seconds * 1000.0 + 0.5);

    // Select motor movement
    if (strcmp(command, "FWD") == 0) {
        driveMotors(true, true);
    }
    else if (strcmp(command, "REV") == 0) {
        driveMotors(false, false);
    }
    else if (strcmp(command, "LEFT") == 0) {
        driveMotors(false, true);
    }
    else if (strcmp(command, "RIGHT") == 0) {
        driveMotors(true, false);
    }
    else {
        lora.println("ERR");
        return;
    }

    // Start timed movement
    startTime = millis();
    runDuration = duration;
    motorsRunning = true;

    lora.println("ACK");
}

void setup() {

    // Configure L298N pins
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENA, OUTPUT);
    pinMode(ENB, OUTPUT);

    stopMotors();

    Serial.begin(9600);
    lora.begin(9600);

    systemReady = true;

    lora.println("FIELDLINK CAR READY");

    // Run on every power-on or reset
    startSequence();
}

void loop() {

    // Receive one character at a time
    if (lora.available() > 0) {
        char c = lora.read();

        if (c == '\r') {
            return;
        }

        if (c == '\n') {
            if (!discardingCommand) {
                command[index] = '\0';
                handleCommand();
            }

            index = 0;
            discardingCommand = false;
        }
        else if (discardingCommand) {
            // Ignore until newline
        }
        else if (index < sizeof(command) - 1) {
            command[index++] = c;
        }
        else {
            discardingCommand = true;
            lora.println("ERR");
        }
    }

    // Automatic startup movement
    updateStartup();

    // Automatic timed-movement stop
    if (motorsRunning &&
        millis() - startTime >= runDuration) {

        stopMotors();
        lora.println("DONE");
    }
}
