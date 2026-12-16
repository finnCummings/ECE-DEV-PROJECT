/*
 * FIELDLINK TST-002 remote-node Arduino Nano firmware (RECONSTRUCTION)
 * Reconstructed from the code discussed in project conversation.
 * User reported updating the startup message to lora.println("FIELDLINK READY").
 * Exact uploaded sketch and binary not provided or independently archived.
 */
#include <SoftwareSerial.h>
#include <string.h>

const byte LORA_RX = 2;   // Nano D2 <- radio TXD
const byte LORA_TX = 3;   // Nano D3 -> level divider -> radio RXD
SoftwareSerial lora(LORA_RX, LORA_TX);

char command[16];
byte index = 0;
bool discardingCommand = false;

void setup() {
    Serial.begin(9600); // USB debugging if attached
    lora.begin(9600);   // Radio UART: nominal 9600 baud
    lora.println("FIELDLINK READY"); // User confirmed wireless startup message
}

void loop() {
    if (lora.available() > 0) {
        char receivedCharacter = lora.read();
        if (receivedCharacter == '\n') {
            if (discardingCommand == false) {
                command[index] = '\0';
                Serial.print("Received: ");
                Serial.println(command);
                if (strcmp(command, "PING") == 0) {
                    lora.print("PONG\n");
                    Serial.println("Sent: PONG");
                } else {
                    lora.print("ERR\n");
                    Serial.println("Sent: ERR");
                }
            }
            index = 0;
            discardingCommand = false;
        } else if (discardingCommand == true) {
            // Ignore oversized message until delimiter arrives.
        } else if (index < sizeof(command) - 1) {
            command[index] = receivedCharacter;
            index++;
        } else {
            discardingCommand = true;
            lora.print("ERR\n");
            Serial.println("Error: Command too long");
        }
    }
}
