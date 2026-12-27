#include "Parser.h"

#include <cctype>
#include <regex>
#include <sstream>
#include <string>

namespace {
std::string trim(const std::string& text) {
    int begin = 0;
    while (begin < static_cast<int>(text.size()) && std::isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }
    int end = static_cast<int>(text.size());
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(begin, end - begin);
}

bool parseDouble(const std::string& text, double& value) {
    if (text.empty()) {
        return false;
    }
    static const std::regex numberRegex(
        "^[+-]?((([0-9]+\\.?[0-9]*)|(\\.[0-9]+))([eE][+-]?[0-9]+)?)$");
    if (!std::regex_match(text, numberRegex)) {
        return false;
    }
    try {
        std::size_t used = 0;
        value = std::stod(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}
}

bool parseComplex(const std::string& text, std::complex<double>& result) {
    std::string value = trim(text);
    if (value.empty()) {
        return false;
    }

    static const std::regex realRegex(
        "^[+-]?((([0-9]+\\.?[0-9]*)|(\\.[0-9]+))([eE][+-]?[0-9]+)?)$");
    if (std::regex_match(value, realRegex)) {
        double realPart = 0.0;
        if (!parseDouble(value, realPart)) {
            return false;
        }
        result = std::complex<double>(realPart, 0.0);
        return true;
    }

    if (value.back() != 'i' && value.back() != 'I') {
        return false;
    }

    std::string imagText = value.substr(0, value.size() - 1);
    if (imagText.empty()) {
        imagText = "1";
    } else if (imagText == "+") {
        imagText = "1";
    } else if (imagText == "-") {
        imagText = "-1";
    }

    if (imagText.size() > 1 && (imagText.back() == '+' || imagText.back() == '-')) {
        std::string realText = imagText.substr(0, imagText.size() - 1);
        double realPart = 0.0;
        if (!parseDouble(realText, realPart)) {
            return false;
        }
        double imaginaryPart = imagText.back() == '+' ? 1.0 : -1.0;
        result = std::complex<double>(realPart, imaginaryPart);
        return true;
    }

    int separator = -1;
    for (int i = 1; i < static_cast<int>(imagText.size()); ++i) {
        if (imagText[i] == '+' || imagText[i] == '-') {
            separator = i;
            break;
        }
    }

    if (separator == -1) {
        double imaginaryPart = 0.0;
        if (!parseDouble(imagText, imaginaryPart)) {
            return false;
        }
        result = std::complex<double>(0.0, imaginaryPart);
        return true;
    }

    std::string realText = imagText.substr(0, separator);
    std::string imaginaryText = imagText.substr(separator);
    double realPart = 0.0;
    double imaginaryPart = 0.0;
    if (!parseDouble(realText, realPart) || !parseDouble(imaginaryText, imaginaryPart)) {
        return false;
    }
    result = std::complex<double>(realPart, imaginaryPart);
    return true;
}

bool parsePositiveInteger(const std::string& text, int& result) {
    std::string value = trim(text);
    if (value.empty()) {
        return false;
    }
    static const std::regex integerRegex("^[+]?[0-9]+$");
    if (!std::regex_match(value, integerRegex)) {
        return false;
    }
    try {
        long long parsed = std::stoll(value);
        if (parsed <= 0 || parsed > 2147483647LL) {
            return false;
        }
        result = static_cast<int>(parsed);
        return true;
    } catch (...) {
        return false;
    }
}

bool parseMatrix(const std::string& input, Matrix& result) {
    std::string text = trim(input);
    if (text.size() < 2 || text.front() != '[' || text.back() != ']') {
        return false;
    }

    std::string inside = text.substr(1, text.size() - 2);
    if (inside.empty()) {
        return false;
    }

    std::vector<std::string> rowStrings;
    std::stringstream rowStream(inside);
    std::string rowText;
    while (std::getline(rowStream, rowText, ';')) {
        rowStrings.push_back(rowText);
    }

    if (rowStrings.size() > 100) {
        return false;
    }

    std::vector<std::vector<std::string>> rows;
    int columnCount = -1;
    for (std::string& rawRow : rowStrings) {
        std::string row = trim(rawRow);
        if (row.empty()) {
            return false;
        }
        std::vector<std::string> elements;
        std::stringstream elementStream(row);
        std::string elementText;
        while (elementStream >> elementText) {
            elements.push_back(elementText);
        }
        if (elements.empty() || static_cast<int>(elements.size()) > 100) {
            return false;
        }
        if (columnCount == -1) {
            columnCount = static_cast<int>(elements.size());
        } else if (static_cast<int>(elements.size()) != columnCount) {
            return false;
        }
        rows.push_back(elements);
    }

    Matrix parsed(static_cast<int>(rows.size()), columnCount);
    for (int row = 0; row < static_cast<int>(rows.size()); ++row) {
        for (int column = 0; column < columnCount; ++column) {
            std::complex<double> value;
            if (!parseComplex(rows[row][column], value)) {
                return false;
            }
            parsed.at(row, column) = value;
        }
    }
    result = parsed;
    return true;
}
