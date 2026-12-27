#include <iostream>
#include <string>

#include "Matrix.h"
#include "Parser.h"
#include "Operations.h"
#include "Formatter.h"

int main() {
    std::string firstText;
    if (!std::getline(std::cin, firstText)) {
        std::cout << "ERROR\n";
        return 0;
    }

    Matrix first;
    if (!parseMatrix(firstText, first)) {
        std::cout << "ERROR\n";
        return 0;
    }

    std::string operatorText;
    if (!std::getline(std::cin, operatorText)) {
        std::cout << "ERROR\n";
        return 0;
    }

    while (!operatorText.empty() && (operatorText[0] == ' ' || operatorText[0] == '\t')) {
        operatorText.erase(operatorText.begin());
    }
    while (!operatorText.empty() && (operatorText.back() == ' ' || operatorText.back() == '\t' ||
                                      operatorText.back() == '\r')) {
        operatorText.pop_back();
    }

    if (operatorText.size() != 1) {
        std::cout << "ERROR\n";
        return 0;
    }

    char operation = operatorText[0];
    Matrix result;

    if (operation == '+' || operation == '-' || operation == '*' || operation == '/') {
        std::string secondText;
        if (!std::getline(std::cin, secondText)) {
            std::cout << "ERROR\n";
            return 0;
        }

        Matrix second;
        if (!parseMatrix(secondText, second)) {
            std::cout << "ERROR\n";
            return 0;
        }

        bool valid = false;
        if (operation == '+') {
            valid = addMatrices(first, second, result);
        } else if (operation == '-') {
            valid = subtractMatrices(first, second, result);
        } else if (operation == '*') {
            valid = multiplyMatrices(first, second, result);
        } else {
            valid = divideMatrices(first, second, result);
        }

        if (!valid) {
            std::cout << "ERROR\n";
            return 0;
        }
        std::cout << formatMatrix(result) << '\n';
        return 0;
    }

    if (operation == '^') {
        std::string exponentText;
        if (!std::getline(std::cin, exponentText)) {
            std::cout << "ERROR\n";
            return 0;
        }
        int exponent = 0;
        if (!parsePositiveInteger(exponentText, exponent) || !powerMatrix(first, exponent, result)) {
            std::cout << "ERROR\n";
            return 0;
        }
        std::cout << formatMatrix(result) << '\n';
        return 0;
    }

    if (operation == 'T') {
        result = transposeMatrix(first);
        std::cout << formatMatrix(result) << '\n';
        return 0;
    }

    if (operation == 'D') {
        std::complex<double> determinantValue;
        if (!determinant(first, determinantValue)) {
            std::cout << "ERROR\n";
            return 0;
        }
        Matrix output(1, 1);
        output.at(0, 0) = determinantValue;
        std::cout << formatMatrix(output) << '\n';
        return 0;
    }

    if (operation == 'I') {
        if (!inverseMatrix(first, result)) {
            std::cout << "ERROR\n";
            return 0;
        }
        std::cout << formatMatrix(result) << '\n';
        return 0;
    }

    std::cout << "ERROR\n";
    return 0;
}
