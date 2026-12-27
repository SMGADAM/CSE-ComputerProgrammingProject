#ifndef FORMATTER_H
#define FORMATTER_H

#include <string>
#include "Matrix.h"

std::string formatComplex(const std::complex<double>& value);
std::string formatMatrix(const Matrix& matrix);

#endif
