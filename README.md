# Matrix Multiplication Performance

This project compares the performance of two matrix multiplication methods using different loop orders (`ijk` and `ikj`). Both methods multiply square matrices and produce the same result. The `ikj` method accesses consecutive elements in memory to improve cache locality.

## Compile

```bash
g++ -std=c++11 -O2 matmul.cpp -o matmul
```

## Run

Run either method by specifying the loop order and matrix size:

```bash
./matmul ijk 512
./matmul ikj 512
```

The program generates the input matrices automatically. It outputs the loop order, matrix size, execution time in seconds, and checksum, separated by commas.

## Test

```bash
./matmul check 512
```

This checks that both methods produce the same result and prints `PASS` if the correctness tests succeed.
