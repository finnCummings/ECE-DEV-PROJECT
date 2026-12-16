/* 
12/15/2026 
TST_001

Objective: Test Signal Transmission & Transmission Reception
*/



#include <string.h>

char command[16];
byte index = 0;
bool discardingCommand = false;  // NEW

void setup() {
    Serial.begin(9600);
}

void loop() {

    if (Serial.available() > 0) {

        char receivedCharacter = Serial.read();

        if (receivedCharacter == '\n') {

            // NEW: Only process valid-length commands
            if (discardingCommand == false) {

                command[index] = '\0';

                if (strcmp(command, "PING") == 0) {
                    Serial.print("PONG\n");
                }
                else {
                    Serial.print("ERR\n");
                }
            }

            // NEW: Reset after every completed line
            index = 0;
            discardingCommand = false;
        }

        // NEW: Ignore characters if command is too long
        else if (discardingCommand == true) {
            // Do nothing until newline arrives
        }

        else if (index < sizeof(command) - 1) {
            command[index] = receivedCharacter;
            index++;
        }

        else {
            // NEW: Buffer is full; reject this command
            discardingCommand = true;
            Serial.print("ERR\n");
        }
    }
}
