#include "Formatter.h"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace {
const double FORMAT_TOLERANCE = 1e-12;

std::string formatReal(double value) {
    if (std::abs(value) < FORMAT_TOLERANCE) {
        value = 0.0;
    }
    std::ostringstream output;
    output << std::setprecision(10);
    output << value;
    return output.str();
}
}

std::string formatComplex(const std::complex<double>& value) {
    double realPart = value.real();
    double imaginaryPart = value.imag();

    if (std::abs(realPart) < FORMAT_TOLERANCE) {
        realPart = 0.0;
    }
    if (std::abs(imaginaryPart) < FORMAT_TOLERANCE) {
        imaginaryPart = 0.0;
    }

    if (realPart == 0.0 && imaginaryPart == 0.0) {
        return "0";
    }

    if (imaginaryPart == 0.0) {
        return formatReal(realPart);
    }

    if (realPart == 0.0) {
        if (imaginaryPart == 1.0) {
            return "i";
        }
        if (imaginaryPart == -1.0) {
            return "-i";
        }
        return formatReal(imaginaryPart) + "i";
    }

    std::string result = formatReal(realPart);
    if (imaginaryPart > 0.0) {
        result += '+';
        if (imaginaryPart == 1.0) {
            result += "i";
        } else {
            result += formatReal(imaginaryPart) + "i";
        }
    } else {
        double magnitude = -imaginaryPart;
        result += '-';
        if (magnitude == 1.0) {
            result += "i";
        } else {
            result += formatReal(magnitude) + "i";
        }
    }
    return result;
}

std::string formatMatrix(const Matrix& matrix) {
    std::string result = "[";
    for (int row = 0; row < matrix.rowCount(); ++row) {
        if (row > 0) {
            result += ';';
        }
        for (int column = 0; column < matrix.columnCount(); ++column) {
            if (column > 0) {
                result += ' ';
            }
            result += formatComplex(matrix.at(row, column));
        }
    }
    result += ']';
    return result;
}
