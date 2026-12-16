
import serial
import time
import csv

PORT = "COM4"
BAUD_RATE = 9600
TEST_COUNT = 100

results = []

with serial.Serial(PORT, BAUD_RATE, timeout=3) as radio:

    # Allow the serial interface to stabilize.
    time.sleep(2)

    # Discard startup messages already received.
    radio.reset_input_buffer()

    for test_number in range(1, TEST_COUNT + 1):

        start_time = time.perf_counter()

        radio.write(b"PING\n")
        radio.flush()

        response = radio.readline().decode(
            "ascii", errors="replace"
        ).strip()

        elapsed_ms = (
            time.perf_counter() - start_time
        ) * 1000

        passed = response == "PONG"

        results.append([
            test_number,
            response,
            round(elapsed_ms, 3),
            passed
        ])

        print(
            f"Test {test_number:03d}: "
            f"{response!r} | "
            f"{elapsed_ms:.2f} ms | "
            f"{'PASS' if passed else 'FAIL'}"
        )

        time.sleep(0.1)

with open("tst002_results.csv", "w", newline="") as file:
    writer = csv.writer(file)

    writer.writerow([
        "Test",
        "Response",
        "Response Time (ms)",
        "Pass"
    ])

    writer.writerows(results)

passes = sum(row[3] for row in results)

print("\nFIELDLINK TST-002 SUMMARY")
print(f"Tests: {TEST_COUNT}")
print(f"Passed: {passes}")
print(f"Failed: {TEST_COUNT - passes}")
print("Results saved to tst002_results.csv")
