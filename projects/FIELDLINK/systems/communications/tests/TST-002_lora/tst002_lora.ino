/*
 PROJECT: FIELDLINK
 TEST ID: TST-002
 TEST: Bidirectional LoRa PING/PONG
 DEVICE: Arduino Nano - Remote Node
 12/16/2026
*/

#include <SoftwareSerial.h>
#include <string.h>

// LoRa UART connections
const byte LORA_RX = 2;
const byte LORA_TX = 3;

// Create a second serial interface
SoftwareSerial lora(LORA_RX, LORA_TX);

// Command buffer
char command[32];
byte index = 0;

// Parser state
bool discardingCommand = false;

void setup() {

    // USB serial for debugging
    Serial.begin(9600);

    // UART communication with LoRa module
    lora.begin(9600);

    lora.println("FIELDLINK READY");
}

void loop() {

    // Check for incoming data from LoRa
    if (lora.available() > 0) {

        char receivedCharacter = lora.read();

        // Complete command received
        if (receivedCharacter == '\n') {

            if (discardingCommand == false) {

                command[index] = '\0';

                // Display received command on laptop
                Serial.print("Received: ");
                Serial.println(command);

                // Compare command
                if (strcmp(command, "PING") == 0) {

                    lora.print("PONG\n");
                    Serial.println("Sent: PONG");

                }
                else {

                    lora.print("ERR\n");
                    Serial.println("Sent: ERR");

                }
            }

            // Prepare for next command
            index = 0;
            discardingCommand = false;
        }

        // Discard invalid oversized command
        else if (discardingCommand == true) {
            // Ignore until newline
        }

        // Store incoming character
        else if (index < sizeof(command) - 1) {

            command[index] = receivedCharacter;
            index++;

        }

        // Buffer overflow protection
        else {

            discardingCommand = true;
            lora.print("ERR\n");
            Serial.println("Error: Command too long");

        }
    }
}
