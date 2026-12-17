
import serial
import time

radio = serial.Serial("COM4", 9600, timeout=2)

previousStatus = None

print("FIELDLINK TST-004")
print("Monitoring remote node...")

try:
    while True:

        radio.reset_input_buffer()
        radio.write(b"STATUS\n")

        response = radio.readline().decode(
            "ascii", errors="replace"
        ).strip()

        if response == "READY":
            currentStatus = "READY"

        elif response == "STANDBY":
            currentStatus = "STANDBY"

        elif response == "":
            currentStatus = "NO SIGNAL"

        elif response == "FIELDLINK READY":
            print("EVENT: REMOTE STARTUP")
            continue

        else:
            currentStatus = "ERROR"

        # Only report when the status changes
        if currentStatus != previousStatus:
            print("STATUS CHANGE:", currentStatus)

            previousStatus = currentStatus

        time.sleep(1)

except KeyboardInterrupt:
    print("\nMonitoring stopped.")

finally:
    radio.close()
