/*
 * PROJECT:     FIELDLINK
 * TEST ID:     TST-001
 * TEST NAME:   Wired UART PING/PONG — preliminary TX smoke check
 * DATE:        2026-12-15
 * AUTHOR:      Finn Cummings
 *
 * HARDWARE:    Arduino Nano (remote-node controller)
 * BAUD RATE:   9600
 *
 * OBJECTIVE:
 * Confirm basic USB-to-Nano serial transmission before
 * implementing UART reception and PING/PONG parsing.
 *
 * STATUS:      Preliminary TX observed; full TST-001 not verified.
 *
 * NOTE:
 * The observed behavior was reported from the Nano Serial Monitor.
 * This code is a reconstructed copy of the uploaded sketch, with
 * Initialize() renamed to Arduino's required setup() function.
 */

void setup() {
    Serial.begin(9600);  // Initialize serial at 9600 baud
}

void loop() {
    Serial.println("FIELDLINK READY");  // Transmit status line
    delay(1000);                         // Wait about 1 second
}
