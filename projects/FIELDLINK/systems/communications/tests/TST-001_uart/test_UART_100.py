import serial
import time
import csv

PORT = "COM3"
BAUD_RATE = 9600
NUMBER_OF_TESTS = 100

results = []

with serial.Serial(PORT, BAUD_RATE, timeout=1) as arduino:

    # Opening the port can reset the Nano.
    time.sleep(2)

    # Remove any startup messages.
    arduino.reset_input_buffer()

    for test_number in range(1, NUMBER_OF_TESTS + 1):

        start_time = time.perf_counter()

        # Send the PING command.
        arduino.write(b"PING\n")

        # Wait for the Arduino's response.
        response = arduino.readline().decode(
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

with open("tst001_results.csv", "w", newline="") as file:
    writer = csv.writer(file)

    writer.writerow([
        "Test",
        "Response",
        "Response Time (ms)",
        "Pass"
    ])

    writer.writerows(results)

passes = sum(result[3] for result in results)
failures = NUMBER_OF_TESTS - passes

print("\nFIELDLINK TST-001 SUMMARY")
print(f"Total tests: {NUMBER_OF_TESTS}")
print(f"Passed: {passes}")
print(f"Failed: {failures}")
print("Results saved to tst001_results.csv")
