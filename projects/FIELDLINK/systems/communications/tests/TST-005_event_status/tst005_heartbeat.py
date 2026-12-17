"""FIELDLINK TST-005 first-stage heartbeat monitoring reference, 2026-12-16.
Script provided during the chat; operator confirmed bench behavior but did not
supply byte-exact executed Python file or a raw terminal log.
"""
import serial
import time

PORT = "COM4"
BAUD = 9600
HEARTBEAT_INTERVAL = 1.0
RESPONSE_TIMEOUT = 2.0
MAX_MISSES = 2
sequence = 0
missed_heartbeats = 0
link_status = "UNKNOWN"

with serial.Serial(PORT, BAUD, timeout=0.1) as lora:
    print("FIELDLINK TST-005")
    print("Sequenced heartbeat monitor")
    print("Press Ctrl+C to stop\n")
    try:
        while True:
            start = time.monotonic()
            command = f"HB,{sequence}"
            expected = f"ACK,{sequence}"
            lora.write((command + "\n").encode("ascii"))
            print("TX:", command)
            matched = False
            deadline = start + RESPONSE_TIMEOUT
            while time.monotonic() < deadline:
                response = lora.readline().decode(
                    "ascii", errors="replace"
                ).strip()
                if not response:
                    continue
                if response == expected:
                    matched = True
                    break
                elif response == "FIELDLINK READY":
                    print("EVENT: REMOTE STARTUP")
                else:
                    print("UNMATCHED:", response)
            if matched:
                missed_heartbeats = 0
                if link_status != "CONNECTED":
                    link_status = "CONNECTED"
                    print("LINK: CONNECTED")
            else:
                missed_heartbeats += 1
                print("MISSED:", missed_heartbeats)
                if missed_heartbeats >= MAX_MISSES:
                    if link_status != "NO SIGNAL":
                        link_status = "NO SIGNAL"
                        print("LINK: NO SIGNAL")
            sequence = (sequence + 1) % 256
            elapsed = time.monotonic() - start
            if elapsed < HEARTBEAT_INTERVAL:
                time.sleep(HEARTBEAT_INTERVAL - elapsed)
    except KeyboardInterrupt:
        print("\nMonitoring stopped")
