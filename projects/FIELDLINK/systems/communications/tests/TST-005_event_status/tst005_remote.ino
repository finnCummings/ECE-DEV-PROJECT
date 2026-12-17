/*
 FIELDLINK TST-005: Sequenced Heartbeat
 Arduino Nano / EBYTE LoRa using SoftwareSerial D2 RX, D3 TX, 9600 baud.
 Reference implementation supplied during 2026-12-16 session.
 Operator reported uploading firmware and passing the listed manual checks;
 byte-for-byte source/compiled binary of uploaded sketch was not supplied.
*/
#include <SoftwareSerial.h>
#include <string.h>
const byte LORA_RX = 2;
const byte LORA_TX = 3;
SoftwareSerial lora(LORA_RX, LORA_TX);
char command[32];
byte index = 0;
bool discardingCommand = false;
bool systemReady = true;

void handleHeartbeat() {
    char *sequence = command + 3;
    unsigned int value = 0;
    bool valid = (*sequence != '\0');
    for (char *p = sequence; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            valid = false;
            break;
        }
        int digit = *p - '0';
        if (value > 25 || (value == 25 && digit > 5)) {
            valid = false;
            break;
        }
        value = value * 10 + digit;
    }
    if (valid) {
        lora.print("ACK,");
        lora.println(value);
        Serial.print("Heartbeat ACK: ");
        Serial.println(value);
    } else {
        lora.println("ERR");
        Serial.println("Invalid heartbeat");
    }
}

void handleCommand() {
    Serial.print("Received: ");
    Serial.println(command);
    if (strncmp(command, "HB,", 3) == 0) {
        handleHeartbeat();
    } else if (strcmp(command, "PING") == 0) {
        if (systemReady) {
            lora.println("PONG");
            Serial.println("Sent: PONG");
        } else {
            lora.println("PING");
            Serial.println("Sent: PING");
        }
    } else if (strcmp(command, "STATUS") == 0) {
        if (systemReady) {
            lora.println("READY");
            Serial.println("Sent: READY");
        } else {
            lora.println("STANDBY");
            Serial.println("Sent: STANDBY");
        }
    } else if (strcmp(command, "SET,STANDBY") == 0) {
        systemReady = false;
        lora.println("ACK");
        Serial.println("State: STANDBY");
    } else if (strcmp(command, "SET,READY") == 0) {
        systemReady = true;
        lora.println("ACK");
        Serial.println("State: READY");
    } else {
        lora.println("ERR");
        Serial.println("Invalid command");
    }
}

void setup() {
    Serial.begin(9600);
    lora.begin(9600);
    lora.println("FIELDLINK READY");
    Serial.println("FIELDLINK READY");
}

void loop() {
    if (lora.available() > 0) {
        char receivedCharacter = lora.read();
        if (receivedCharacter == '\r') return;
        if (receivedCharacter == '\n') {
            if (!discardingCommand) {
                command[index] = '\0';
                handleCommand();
            }
            index = 0;
            discardingCommand = false;
        } else if (discardingCommand) {
            // Discard until newline.
        } else if (index < sizeof(command) - 1) {
            command[index] = receivedCharacter;
            index++;
        } else {
            discardingCommand = true;
            lora.println("ERR");
            Serial.println("Error: Command too long");
        }
    }
}
