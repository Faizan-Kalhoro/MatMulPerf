#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Matrix = std::vector<double>;

// C is already initialized to zero. Matrices use row-major storage.
void multiply_ijk(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double sum = 0.0;
            for (int k = 0; k < n; ++k) {
                sum += a[i*n + k] * b[k*n + j];
            }
            c[i*n + j] = sum;
        }
    }
}

void multiply_ikj(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double aik = a[i*n + k];
            for (int j = 0; j < n; ++j) {
                c[i*n + j] += aik * b[k*n + j];
            }
        }
    }
}

void multiply(const std::string& order, const Matrix& a, const Matrix& b,
              Matrix& c, int n) {
    if (order == "ijk") multiply_ijk(a, b, c, n);
    else if (order == "ikj") multiply_ikj(a, b, c, n);
    else throw std::invalid_argument("Unknown loop order");
}

void initialize(Matrix& a, Matrix& b) {
    for (size_t i = 0; i < a.size(); ++i) {
        a[i] = static_cast<double>((i * 17 + 3) % 19) - 9.0;
        b[i] = static_cast<double>((i * 13 + 5) % 23) - 11.0;
    }
}

bool verify_known_answer(const std::string& order) {
    Matrix a{1, 2, 3, 4}, b{5, 6, 7, 8};
    Matrix c(4), expected{19, 22, 43, 50};
    multiply(order, a, b, c, 2);
    return c == expected;
}

bool verify(int n) {
    Matrix a{1, 2, 3, 4}, b{5, 6, 7, 8};
    Matrix c(4), d(4), expected{19, 22, 43, 50};
    multiply("ijk", a, b, c, 2);
    multiply("ikj", a, b, d, 2);
    if (c != expected || d != expected) return false;
    size_t count = static_cast<size_t>(n) * n;
    a.resize(count); b.resize(count); initialize(a, b);
    c.assign(count, 0.0); d.assign(count, 0.0);
    multiply("ijk", a, b, c, n);
    multiply("ikj", a, b, d, n);
    return c == d;
}

int main(int argc, char** argv) {
    try {
        if (argc != 3) {
            std::cerr << "Usage: ./matmul ijk|ikj|check|check-ijk|check-ikj N\n";
            return 1;
        }
        std::string order = argv[1];
        int n = std::stoi(argv[2]);
        if (n < 1 || n > 4096) throw std::invalid_argument("N out of range");
        if (order == "check-ijk" || order == "check-ikj") {
            bool ok = verify_known_answer(order.substr(6));
            std::cout << (ok ? "PASS" : "FAIL") << " known 2x2 "
                      << order.substr(6) << '\n';
            return ok ? 0 : 1;
        }
        if (order == "check") {
            bool ok = verify(n);
            std::cout << (ok ? "PASS" : "FAIL") << " correctness N=" << n << '\n';
            return ok ? 0 : 1;
        }
        size_t count = static_cast<size_t>(n) * n;
        Matrix a(count), b(count), c(count, 0.0);
        initialize(a, b);
        auto start = std::chrono::steady_clock::now();
        multiply(order, a, b, c, n);
        auto end = std::chrono::steady_clock::now();
        // Read the result outside the timed region to keep the computation observable.
        double checksum = 0.0;
        for (double x : c) checksum += x;
        double seconds = std::chrono::duration<double>(end - start).count();
        std::cout << order << ',' << n << ',' << std::fixed << std::setprecision(9)
                  << seconds << ',' << std::setprecision(0) << checksum << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
