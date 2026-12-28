#ifndef TEST_HELPER_H
#define TEST_HELPER_H

#include <cmath>
#include <complex>
#include <cstdlib>
#include <iostream>
#include <string>
#include "Matrix.h"
#include "Formatter.h"

inline void require(bool condition, const std::string& message = "assertion failed") {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

inline bool complexNear(const std::complex<double>& first,
                       const std::complex<double>& second,
                       double tolerance = 1e-8) {
    return std::abs(first.real() - second.real()) <= tolerance &&
           std::abs(first.imag() - second.imag()) <= tolerance;
}

inline void printMatrix(const std::string& label, const Matrix& matrix) {
    std::cout << label << ": " << formatMatrix(matrix) << '\n';
}

inline void printComplex(const std::string& label, const std::complex<double>& value) {
    std::cout << label << ": " << formatComplex(value) << '\n';
}

#endif
