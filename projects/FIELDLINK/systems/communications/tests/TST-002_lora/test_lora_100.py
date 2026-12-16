# FIELDLINK TST-002: reference reconstruction of the 100-exchange host test.
# This script is based on the previously provided code and settings.
# The exact script that generated tst002_results.csv was NOT uploaded.
import csv
import time
import serial

PORT = "COM4"
BAUD_RATE = 9600
TEST_COUNT = 100
results = []

with serial.Serial(PORT, BAUD_RATE, timeout=3) as radio:
    time.sleep(2)
    radio.reset_input_buffer()
    for number in range(1, TEST_COUNT + 1):
        start = time.perf_counter()
        radio.write(b"PING\n")
        radio.flush()
        response = radio.readline().decode("ascii", errors="replace").strip()
        elapsed_ms = (time.perf_counter() - start) * 1000
        passed = response == "PONG"
        results.append([number, response, round(elapsed_ms, 3), passed])
        print(f"Test {number:03d}: {response!r} | {elapsed_ms:.2f} ms | {'PASS' if passed else 'FAIL'}")
        time.sleep(0.1)

with open("tst002_results.csv", "w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["Test", "Response", "Response Time (ms)", "Pass"])
    writer.writerows(results)

passes = sum(row[3] for row in results)
print(f"TST-002: {passes}/{TEST_COUNT} passed; {TEST_COUNT - passes} failed")
