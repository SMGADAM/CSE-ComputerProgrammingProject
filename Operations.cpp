#include "Operations.h"

#include <algorithm>
#include <cmath>

namespace {
double matrixMaximum(const Matrix& matrix) {
    double maximum = 0.0;
    for (int row = 0; row < matrix.rowCount(); ++row) {
        for (int column = 0; column < matrix.columnCount(); ++column) {
            maximum = std::max(maximum, std::abs(matrix.at(row, column)));
        }
    }
    return maximum;
}

double singularTolerance(const Matrix& matrix) {
    return 1e-10 * std::max(1.0, matrixMaximum(matrix));
}

bool findPivot(Matrix& matrix, int column, int size, int& pivotRow) {
    pivotRow = column;
    double largest = std::abs(matrix.at(column, column));
    for (int row = column + 1; row < size; ++row) {
        double candidate = std::abs(matrix.at(row, column));
        if (candidate > largest) {
            largest = candidate;
            pivotRow = row;
        }
    }
    if (largest <= singularTolerance(matrix)) {
        return false;
    }
    return true;
}

void swapRows(Matrix& matrix, int firstRow, int secondRow) {
    for (int column = 0; column < matrix.columnCount(); ++column) {
        std::swap(matrix.at(firstRow, column), matrix.at(secondRow, column));
    }
}
}

bool addMatrices(const Matrix& first, const Matrix& second, Matrix& result) {
    if (first.rowCount() != second.rowCount() || first.columnCount() != second.columnCount()) {
        return false;
    }
    result = Matrix(first.rowCount(), first.columnCount());
    for (int row = 0; row < first.rowCount(); ++row) {
        for (int column = 0; column < first.columnCount(); ++column) {
            result.at(row, column) = first.at(row, column) + second.at(row, column);
        }
    }
    return true;
}

bool subtractMatrices(const Matrix& first, const Matrix& second, Matrix& result) {
    if (first.rowCount() != second.rowCount() || first.columnCount() != second.columnCount()) {
        return false;
    }
    result = Matrix(first.rowCount(), first.columnCount());
    for (int row = 0; row < first.rowCount(); ++row) {
        for (int column = 0; column < first.columnCount(); ++column) {
            result.at(row, column) = first.at(row, column) - second.at(row, column);
        }
    }
    return true;
}

bool multiplyMatrices(const Matrix& first, const Matrix& second, Matrix& result) {
    if (first.columnCount() != second.rowCount()) {
        return false;
    }
    result = Matrix(first.rowCount(), second.columnCount());
    for (int row = 0; row < first.rowCount(); ++row) {
        for (int column = 0; column < second.columnCount(); ++column) {
            std::complex<double> sum(0.0, 0.0);
            for (int inner = 0; inner < first.columnCount(); ++inner) {
                sum += first.at(row, inner) * second.at(inner, column);
            }
            result.at(row, column) = sum;
        }
    }
    return true;
}

bool powerMatrix(const Matrix& matrix, int exponent, Matrix& result) {
    if (matrix.rowCount() != matrix.columnCount() || exponent <= 0) {
        return false;
    }

    result = Matrix::identity(matrix.rowCount());
    Matrix base = matrix;
    int remaining = exponent;

    while (remaining > 0) {
        if (remaining % 2 == 1) {
            Matrix multiplied;
            if (!multiplyMatrices(result, base, multiplied)) {
                return false;
            }
            result = multiplied;
        }
        remaining /= 2;
        if (remaining > 0) {
            Matrix squared;
            if (!multiplyMatrices(base, base, squared)) {
                return false;
            }
            base = squared;
        }
    }
    return true;
}

Matrix transposeMatrix(const Matrix& matrix) {
    Matrix result(matrix.columnCount(), matrix.rowCount());
    for (int row = 0; row < matrix.rowCount(); ++row) {
        for (int column = 0; column < matrix.columnCount(); ++column) {
            result.at(column, row) = matrix.at(row, column);
        }
    }
    return result;
}

bool determinant(const Matrix& matrix, std::complex<double>& result) {
    if (matrix.rowCount() != matrix.columnCount()) {
        return false;
    }

    Matrix work = matrix;
    int size = matrix.rowCount();
    double tolerance = singularTolerance(matrix);
    std::complex<double> product(1.0, 0.0);

    for (int column = 0; column < size; ++column) {
        int pivotRow = 0;
        double largest = 0.0;
        for (int row = column; row < size; ++row) {
            double candidate = std::abs(work.at(row, column));
            if (candidate > largest) {
                largest = candidate;
                pivotRow = row;
            }
        }
        if (largest <= tolerance) {
            result = std::complex<double>(0.0, 0.0);
            return true;
        }

        if (pivotRow != column) {
            swapRows(work, pivotRow, column);
            product = -product;
        }

        std::complex<double> pivot = work.at(column, column);
        product *= pivot;

        for (int row = column + 1; row < size; ++row) {
            std::complex<double> factor = work.at(row, column) / pivot;
            work.at(row, column) = std::complex<double>(0.0, 0.0);
            for (int otherColumn = column + 1; otherColumn < size; ++otherColumn) {
                work.at(row, otherColumn) -= factor * work.at(column, otherColumn);
            }
        }
    }

    result = product;
    return true;
}

bool inverseMatrix(const Matrix& matrix, Matrix& result) {
    if (matrix.rowCount() != matrix.columnCount()) {
        return false;
    }

    int size = matrix.rowCount();
    double tolerance = singularTolerance(matrix);
    Matrix augmented(size, 2 * size);

    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            augmented.at(row, column) = matrix.at(row, column);
        }
        augmented.at(row, size + row) = std::complex<double>(1.0, 0.0);
    }

    for (int column = 0; column < size; ++column) {
        int pivotRow = column;
        double largest = std::abs(augmented.at(column, column));
        for (int row = column + 1; row < size; ++row) {
            double candidate = std::abs(augmented.at(row, column));
            if (candidate > largest) {
                largest = candidate;
                pivotRow = row;
            }
        }
        if (largest <= tolerance) {
            return false;
        }
        if (pivotRow != column) {
            swapRows(augmented, pivotRow, column);
        }

        std::complex<double> pivot = augmented.at(column, column);
        for (int otherColumn = 0; otherColumn < 2 * size; ++otherColumn) {
            augmented.at(column, otherColumn) /= pivot;
        }

        for (int row = 0; row < size; ++row) {
            if (row == column) {
                continue;
            }
            std::complex<double> factor = augmented.at(row, column);
            if (std::abs(factor) == 0.0) {
                continue;
            }
            for (int otherColumn = 0; otherColumn < 2 * size; ++otherColumn) {
                augmented.at(row, otherColumn) -= factor * augmented.at(column, otherColumn);
            }
            augmented.at(row, column) = std::complex<double>(0.0, 0.0);
        }
    }

    result = Matrix(size, size);
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            result.at(row, column) = augmented.at(row, size + column);
        }
    }
    return true;
}

bool divideMatrices(const Matrix& first, const Matrix& second, Matrix& result) {
    if (second.rowCount() != second.columnCount()) {
        return false;
    }
    Matrix inverse;
    if (!inverseMatrix(second, inverse)) {
        return false;
    }
    return multiplyMatrices(first, inverse, result);
}
