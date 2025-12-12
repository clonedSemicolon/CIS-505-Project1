# CIS 505 Algorithm P1

Palindrome substring implementations with three variants for the center-expansion approach and one Manacher-based variant. All programs read test cases from `input.txt` (one string per line) and write results to their respective output files.

## Files
- `algorithm_1.cpp` – center expansion, writes results to `output_1.txt`.
- `algorithm_1_clock.cpp` – same algorithm with timing (nanoseconds) to `output_1_clock.txt`.
- `algorithm_1_instrument.cpp` – center expansion plus per-center comparison stats to `output_1_instrument.txt`.
- `algorithm_2.cpp` – Manacher’s algorithm, writes results to `output_2.txt`.
- `algorithm_2_clock.cpp` – Manacher’s algorithm with timing to `output_2_clock.txt`.
- `algorithm_2_instrument.cpp` – Manacher’s algorithm with instrumentation to `output_2_instrument.txt`.
- `input.txt` – sample inputs (one per line).
- `expected.txt` – example expected longest palindromic substrings for the bundled `input.txt`.
- Prebuilt binaries (`a1*.exe`, `a2*.exe`) mirror the source variants above.

## Build
Use any C++17+ compiler (example with g++):
```bash
g++ -std=c++17 -O2 algorithm_1.cpp -o a1.exe
g++ -std=c++17 -O2 algorithm_1_clock.cpp -o a1_clock.exe
g++ -std=c++17 -O2 algorithm_1_instrument.cpp -o a1_instrument.exe
g++ -std=c++17 -O2 algorithm_2.cpp -o a2.exe
g++ -std=c++17 -O2 algorithm_2_clock.cpp -o a2_clock.exe
g++ -std=c++17 -O2 algorithm_2_instrument.cpp -o a2_instrument.exe
```

## Run
Ensure `input.txt` is in the same directory, then run any variant (Windows examples):
```bash
./a1.exe
./a1_clock.exe
./a1_instrument.exe
./a2.exe
./a2_clock.exe
./a2_instrument.exe
```
Each program produces its own output file (`output_1*.txt` or `output_2*.txt`) and also prints summaries to stdout.

## Notes
- Input format: one test string per line in `input.txt`.
- To compare against the provided expectations, pair lines of `expected.txt` with the same line numbers in `input.txt`.
- The `_clock` variants print nanosecond timings; the `_instrument` variants add per-center details for analysis.
