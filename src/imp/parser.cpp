#include "../interface/parser.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>

using namespace std;

float MatrixParser::convertToFloat(const string& text) const {
    if (text.empty()) {
        throw runtime_error("Invalid number");
    }

    size_t position = 0;
    float value;

    try {
        value = stof(text, &position);
    } catch (...) {
        throw runtime_error("Invalid number");
    }

    if (position != text.length() || !isfinite(value)) {
        throw runtime_error("Invalid number");
    }

    return value;
}

Complex MatrixParser::parseComplex(const string& token) const {
    if (token.empty()) {
        throw runtime_error("Invalid complex number");
    }

    size_t imaginaryPosition = token.find('i');

    if (imaginaryPosition == string::npos) {
        return Complex(convertToFloat(token), 0.0f);
    }

    if (imaginaryPosition != token.length() - 1) {
        throw runtime_error("Invalid complex number");
    }

    string number = token.substr(0, token.length() - 1);

    if (number.empty() || number == "+") {
        return Complex(0.0f, 1.0f);
    }

    if (number == "-") {
        return Complex(0.0f, -1.0f);
    }

    int separatorPosition = -1;

    for (int i = 1; i < (int)number.length(); i++) {
        if ((number[i] == '+' || number[i] == '-') &&
            number[i - 1] != 'e' &&
            number[i - 1] != 'E') {
            separatorPosition = i;
        }
    }

    if (separatorPosition == -1) {
        return Complex(
            0.0f,
            convertToFloat(number)
        );
    }

    string realPart = number.substr(0, separatorPosition);
    string imaginaryPart = number.substr(separatorPosition);

    if (imaginaryPart == "+") {
        imaginaryPart = "1";
    } else if (imaginaryPart == "-") {
        imaginaryPart = "-1";
    }

    return Complex(
        convertToFloat(realPart),
        convertToFloat(imaginaryPart)
    );
}

Matrix MatrixParser::parse(const string& input) const {
    size_t first = input.find_first_not_of(" \t\n\r");
    size_t last = input.find_last_not_of(" \t\n\r");

    if (first == string::npos) {
        throw runtime_error("Empty input");
    }

    string text = input.substr(first, last - first + 1);

    if (text.length() < 3 || text[0] != '[' || text[text.length() - 1] != ']') {
        throw runtime_error("Invalid matrix format");
    }

    string content = text.substr(1, text.length() - 2);

    Complex temporary[100][100];

    int rowCount = 0;
    int columnCount = -1;

    stringstream rowStream(content);
    string rowText;

    while (getline(rowStream, rowText, ';')) {
        if (rowCount >= 100) {
            throw runtime_error("Too many rows");
        }

        stringstream elementStream(rowText);
        string token;

        int currentColumns = 0;

        while (elementStream >> token) {
            if (currentColumns >= 100) {
                throw runtime_error("Too many columns");
            }

            temporary[rowCount][currentColumns] = parseComplex(token);

            currentColumns++;
        }

        if (currentColumns == 0) {
            throw runtime_error("Empty matrix row");
        }

        if (columnCount == -1) {
            columnCount = currentColumns;
        } else if (currentColumns != columnCount) {
            throw runtime_error("Matrix rows have different lengths");
        }

        rowCount++;
    }

    if (rowCount == 0 || columnCount <= 0) {
        throw runtime_error("Invalid matrix");
    }

    Matrix result(rowCount, columnCount);

    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columnCount; j++) {
            result.setElement(i, j, temporary[i][j]);
        }
    }

    return result;
}
