
import serial

# Connect to the ground LoRa radio
radio = serial.Serial("COM4", 9600, timeout=2)

# Clear any old messages
radio.reset_input_buffer()

# Request remote status
radio.write(b"STATUS\n")

# Wait for the remote response
response = radio.readline().decode(
    "ascii", errors="replace"
).strip()

# Determine operating state
if response == "READY":
    print("STATUS: READY")

elif response == "STANDBY":
    print("STATUS: STANDBY")

elif response == "":
    print("STATUS: NO SIGNAL")

else:
    print("STATUS: ERROR")
    print("Unexpected response:", response)

# Release COM4
radio.close()
