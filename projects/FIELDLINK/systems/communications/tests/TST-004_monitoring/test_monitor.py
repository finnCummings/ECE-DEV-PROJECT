
import serial
import time

radio = serial.Serial("COM4", 9600, timeout=2)

print("FIELDLINK TST-004")
print("Monitoring remote node...")

try:
    while True:

        # Remove old incoming messages
        radio.reset_input_buffer()

        # Request remote status
        radio.write(b"STATUS\n")

        # Wait for response
        response = radio.readline().decode(
            "ascii", errors="replace"
        ).strip()

        # Interpret response
        if response == "READY":
            print("STATUS: READY")

        elif response == "STANDBY":
            print("STATUS: STANDBY")

        elif response == "":
            print("STATUS: NO SIGNAL")

        else:
            print("STATUS: ERROR", response)

        # Pause before next request
        time.sleep(1)

except KeyboardInterrupt:
    print("\nMonitoring stopped.")

finally:
    radio.close()
