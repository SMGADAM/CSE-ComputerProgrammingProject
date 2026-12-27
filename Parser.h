#ifndef PARSER_H
#define PARSER_H

#include <string>
#include "Matrix.h"

bool parseMatrix(const std::string& input, Matrix& result);
bool parseComplex(const std::string& text, std::complex<double>& result);
bool parsePositiveInteger(const std::string& text, int& result);

#endif
