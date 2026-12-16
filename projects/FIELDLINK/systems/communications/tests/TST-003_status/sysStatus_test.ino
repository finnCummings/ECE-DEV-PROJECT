
/*
  PROJECT: FIELDLINK
  TEST ID: TST-003
  TEST: Remote Status Monitoring
  DEVICE: Arduino Nano - Remote Node
  DATE: 12/16/2026

  COMMANDS:
  PING    -> PONG
  STATUS  -> READY or STANDBY
  INVALID -> ERR

  LoRa UART:
  RX = D2
  TX = D3
  Baud Rate = 9600
*/

#include <SoftwareSerial.h>
#include <string.h>

// LoRa UART connections
const byte LORA_RX = 2;
const byte LORA_TX = 3;

// Create software serial interface
SoftwareSerial lora(LORA_RX, LORA_TX);

// Command buffer
char command[32];
byte index = 0;

// Command overflow protection
bool discardingCommand = false;

// Simulated system operating state
bool systemReady = true;


void setup() {

    // USB serial for debugging
    Serial.begin(9600);

    // LoRa UART communication
    lora.begin(9600);

    // Startup messages
    lora.println("FIELDLINK TST-003 READY");
    Serial.println("FIELDLINK TST-003 READY");
}


void loop() {

    // Check for incoming LoRa data
    if (lora.available() > 0) {

        // Read one incoming character
        char receivedCharacter = lora.read();

        // Ignore carriage returns
        if (receivedCharacter == '\r') {
            return;
        }

        // Check for end of command
        if (receivedCharacter == '\n') {

            // Process only valid-length commands
            if (discardingCommand == false) {

                // Terminate the C string
                command[index] = '\0';

                // Display received command over USB
                Serial.print("Received: ");
                Serial.println(command);

                // PING command
                if (strcmp(command, "PING") == 0) {

                    if (systemReady == true){

                        lora.print("PONG\n");
                        Serial.println("Sent: PONG");
                    }
                    else {

                        lora.print("PING\n");
                        Serial.println("Sent: PING");
                    }
                }
                // STATUS command
                else if (strcmp(command, "STATUS") == 0) {

                    if (systemReady == true) {

                        lora.print("READY\n");
                        Serial.println("Sent: READY");

                    }
                    else {

                        lora.print("STANDBY\n");
                        Serial.println("Sent: STANDBY");

                    }
            }

                // SET STANDBY
                else if (strcmp(command, "SET,STANDBY") == 0) {

                    systemReady = false;

                    lora.print("ACK\n");
                    Serial.println("System changed to STANDBY");
                }

                // SET READY
                else if (strcmp(command, "SET,READY") == 0) {

                    systemReady = true;

                    lora.print("ACK\n");
                    Serial.println("System changed to READY");
                }

                // Invalid command
                else {

                    lora.print("ERR\n");
                    Serial.println("Sent: ERR");

                }
            }

            // Reset command parser
            index = 0;
            discardingCommand = false;
        }

        // Ignore remaining bytes of oversized command
        else if (discardingCommand == true) {

            // Wait until newline
        }

        // Store incoming character
        else if (index < sizeof(command) - 1) {

            command[index] = receivedCharacter;
            index++;

        }

        // Buffer overflow
        else {

            discardingCommand = true;

            lora.print("ERR\n");
            Serial.println("Error: Command too long");
        }
    }
}
