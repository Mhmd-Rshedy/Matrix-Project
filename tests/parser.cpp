
/**
 * Created By: Ahmed Mohamed Zaki Mohamed
 * Id: 2400185
 */

#include "../src/interface/parser.h"
#include <iostream>
#include <cmath>

using namespace std;

bool checkElement(
    MatrixParser& parser,
    const string& input,
    int row,
    int column,
    float expectedReal,
    float expectedImaginary
);

bool checkDimensions(
    MatrixParser& parser,
    const string& input,
    int expectedRows,
    int expectedColumns
);

int main() {
    bool allTestsPassed = true;
    MatrixParser parser;

    cout << "Testing Valid Real Numbers" << endl;
    if (!checkElement(parser, "[5]", 0, 0, 5, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[-5]", 0, 0, -5, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[3.14]", 0, 0, 3.14f, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[-2.75]", 0, 0, -2.75f, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[0]", 0, 0, 0, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[10.25 -20.5 0.75]", 0, 1, -20.5f, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1e3]", 0, 0, 1000, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[2E5]", 0, 0, 200000, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[-3e2]", 0, 0, -300, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1.5e-2]", 0, 0, 0.015f, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[2.5E+3]", 0, 0, 2500, 0))
        allTestsPassed = false;

    cout << "\nTesting Valid Complex Numbers" << endl;
    if (!checkElement(parser, "[3+4i]", 0, 0, 3, 4))
        allTestsPassed = false;
    if (!checkElement(parser, "[3-4i]", 0, 0, 3, -4))
        allTestsPassed = false;
    if (!checkElement(parser, "[-3+4i]", 0, 0, -3, 4))
        allTestsPassed = false;
    if (!checkElement(parser, "[-3-4i]", 0, 0, -3, -4))
        allTestsPassed = false;
    if (!checkElement(parser, "[i]", 0, 0, 0, 1))
        allTestsPassed = false;
    if (!checkElement(parser, "[-i]", 0, 0, 0, -1))
        allTestsPassed = false;
    if (!checkElement(parser, "[+i]", 0, 0, 0, 1))
        allTestsPassed = false;
    if (!checkElement(parser, "[5+i]", 0, 0, 5, 1))
        allTestsPassed = false;
    if (!checkElement(parser, "[5-i]", 0, 0, 5, -1))
        allTestsPassed = false;
    if (!checkElement(parser, "[2.5+3.5i]", 0, 0, 2.5f, 3.5f))
        allTestsPassed = false;
    if (!checkElement(parser, "[-2.5-3.5i]", 0, 0, -2.5f, -3.5f))
        allTestsPassed = false;
    if (!checkElement(parser, "[1e3+2e2i]", 0, 0, 1000, 200))
        allTestsPassed = false;
    if (!checkElement(parser, "[1.5e-2-2.5e-1i]", 0, 0, 0.015f, -0.25f))
        allTestsPassed = false;

    cout << "\nTesting Valid Matrices" << endl;
    if (!checkDimensions(parser, "[1]", 1, 1))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1 2;3 4]", 2, 2))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1 2 3;4 5 6]", 2, 3))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1;2;3]", 3, 1))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1 2 3;4 5 6;7 8 9]", 3, 3))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1 2;3 4;5 6]", 3, 2))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1 2 3 4 5]", 1, 5))
        allTestsPassed = false;
    if (!checkDimensions(parser, "[1+2i 3-4i;5+6i 7-8i]", 2, 2))
        allTestsPassed = false;

    cout << "\nTesting Multiple Matrix Elements" << endl;
    if (!checkElement(parser, "[1 2;3 4]", 0, 0, 1, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1 2;3 4]", 0, 1, 2, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1 2;3 4]", 1, 0, 3, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1 2;3 4]", 1, 1, 4, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1+2i 3-4i;5+6i 7-8i]", 0, 0, 1, 2))
        allTestsPassed = false;
    if (!checkElement(parser, "[1+2i 3-4i;5+6i 7-8i]", 0, 1, 3, -4))
        allTestsPassed = false;
    if (!checkElement(parser, "[1+2i 3-4i;5+6i 7-8i]", 1, 0, 5, 6))
        allTestsPassed = false;
    if (!checkElement(parser, "[1+2i 3-4i;5+6i 7-8i]", 1, 1, 7, -8))
        allTestsPassed = false;

    cout << "\nTesting Spaces and Formatting" << endl;
    if (!checkElement(parser, "  [1 2;3 4]  ", 0, 0, 1, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[ 1 2 ; 3 4 ]", 1, 1, 4, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1\t2;3\t4]", 1, 0, 3, 0))
        allTestsPassed = false;
    if (!checkElement(parser, "[1\n2;3\n4]", 1, 1, 4, 0))
        allTestsPassed = false;

    cout << "\nTesting Empty Input" << endl;
    try {
        parser.parse("");
        cout << "Expected: Exception for empty input" << endl;
        cout << "Actual: No exception thrown" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Empty input rejected successfully" << endl;
    }

    cout << "\nTesting Invalid Matrix Format" << endl;
    string invalidMatrices[] = {
        "1 2;3 4",
        "[1 2;3 4",
        "1 2;3 4]",
        "[[1 2;3 4]]",
        "[1 2;3 4]]",
        "[[1 2;3 4]",
        "[]",
        "[ ]",
        "[1 2;;3 4]",
        "[;1 2]",
        "[1 2;]",
        "[1 2 3;4 5]",
        "[1;2 3]",
        "[abc]",
        "[1 x]",
        "[1 2.3.4]",
        "[--5]",
        "[+-5]",
        "[3+4]",
        "[3+4ii]",
        "[3i+4]",
        "[3++4i]",
        "[3+-4i]"
    };

    for (int i = 0; i < 23; i++) {
        try {
            parser.parse(invalidMatrices[i]);
            cout << "Expected: Invalid matrix rejected" << endl;
            cout << "Actual: Matrix accepted" << endl;
            cout << "Input: " << invalidMatrices[i] << endl;
            allTestsPassed = false;
        }
        catch (...) {
            cout << "PASS: " << invalidMatrices[i] << endl;
        }
    }

    cout << "\nTesting Invalid Complex Numbers" << endl;
    string invalidComplex[] = {
        "[3+4ii]",
        "[3i+4]",
        "[3++i]",
        "[3--i]",
        "[+]",
        "[--i]",
        "[3.2.1i]",
        "[4+i5]",
        "[4+5ii]",
        "[+-i]"
    };

    for (int i = 0; i < 10; i++) {
        try {
            parser.parse(invalidComplex[i]);
            cout << "Expected: Invalid complex number rejected" << endl;
            cout << "Actual: Complex number accepted" << endl;
            cout << "Input: " << invalidComplex[i] << endl;
            allTestsPassed = false;
        }
        catch (...) {
            cout << "PASS: " << invalidComplex[i] << endl;
        }
    }

    cout << "\nTesting Invalid Numeric Values" << endl;
    string invalidNumbers[] = {
        "[nan]",
        "[inf]",
        "[-inf]",
        "[1.2.3]",
        "[--10]",
        "[++10]",
        "[.]",
        "[1e]",
        "[1e+]",
        "[1e--3]"
    };

    for (int i = 0; i < 10; i++) {
        try {
            parser.parse(invalidNumbers[i]);
            cout << "Expected: Invalid number rejected" << endl;
            cout << "Actual: Invalid number accepted" << endl;
            cout << "Input: " << invalidNumbers[i] << endl;
            allTestsPassed = false;
        }
        catch (...) {
            cout << "PASS: " << invalidNumbers[i] << endl;
        }
    }

    if (allTestsPassed) {
        cout << "\nALL TESTS PASSED" << endl;
    }
    else {
        cout << "\nSOME TESTS FAILED" << endl;
    }

    return 0;
}

bool checkElement(
    MatrixParser& parser,
    const string& input,
    int row,
    int column,
    float expectedReal,
    float expectedImaginary
) {
    try {
        Matrix result = parser.parse(input);
        Complex value = result.getElement(row, column);

        if (
            round(value.getReal() * 100) == round(expectedReal * 100) &&
            round(value.getImaginary() * 100) == round(expectedImaginary * 100)
        ) {
            cout << "PASS: " << input << endl;
            return true;
        }

        cout << "FAIL: " << input << endl;
        cout << "Expected Real: " << expectedReal << endl;
        cout << "Actual Real: " << value.getReal() << endl;
        cout << "Expected Imaginary: " << expectedImaginary << endl;
        cout << "Actual Imaginary: " << value.getImaginary() << endl;
        return false;
    }
    catch (...) {
        cout << "FAIL: Exception thrown for " << input << endl;
        return false;
    }
}

bool checkDimensions(
    MatrixParser& parser,
    const string& input,
    int expectedRows,
    int expectedColumns
) {
    try {
        Matrix result = parser.parse(input);

        if (
            result.getRows() == expectedRows &&
            result.getColumns() == expectedColumns
        ) {
            cout << "PASS: " << input << endl;
            return true;
        }

        cout << "FAIL: " << input << endl;
        cout
            << "Expected Dimensions: "
            << expectedRows
            << "x"
            << expectedColumns
            << endl;
        cout
            << "Actual Dimensions: "
            << result.getRows()
            << "x"
            << result.getColumns()
            << endl;
        return false;
    }
    catch (...) {
        cout << "FAIL: Exception thrown for " << input << endl;
        return false;
    }
}
