/*
 * FIELDLINK - TST-001: Wired UART command-response prototype
 * Arduino Nano; USB serial; 9600 baud; newline-delimited commands
 *
 * RECONSTRUCTED from the tested implementation discussed with the operator.
 * This is NOT a byte-for-byte archived copy of the exact flashed sketch.
 * Operator reported successful manual tests and a 100/100 automated run.
 */
#include <string.h>

char command[16];                // 15 command bytes + NUL terminator
byte index = 0;
bool discardingCommand = false;

void setup() {
    Serial.begin(9600);
}

void loop() {
    if (Serial.available() > 0) {
        char receivedCharacter = Serial.read();

        if (receivedCharacter == '\n') {
            if (discardingCommand == false) {
                command[index] = '\0';

                if (strcmp(command, "PING") == 0) {
                    Serial.print("PONG\n");
                } else {
                    Serial.print("ERR\n");
                }
            }

            index = 0;
            discardingCommand = false;
        } else if (discardingCommand == true) {
            // Ignore remaining bytes of an oversized command until newline.
        } else if (index < sizeof(command) - 1) {
            command[index] = receivedCharacter;
            index++;
        } else {
            // 16th non-newline byte: reject oversized command once.
            discardingCommand = true;
            Serial.print("ERR\n");
        }
    }
}
