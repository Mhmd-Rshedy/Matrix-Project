/**
 * Created By:
 *              - Nada Sherif Mahmoud 2400891
 *              - Mostafa Mohamed Sayed Shaaban 2400790
 *              - Abdelrahman Sameh Hassan 2400797
 */

#include "../src/interface/matrix.h"
#include <iostream>
#include <cmath>

using namespace std;

bool checkElement(
    const Matrix& matrix,
    int row,
    int column,
    float expectedReal,
    float expectedImaginary
);

bool checkDimensions(
    const Matrix& matrix,
    int expectedRows,
    int expectedColumns
);

int main() {
    bool allTestsPassed = true;

    cout << "Testing Constructors and Getters" << endl;
    try {
        Matrix matrix(2, 3);

        if (!checkDimensions(matrix, 2, 3))
            allTestsPassed = false;

        if (!checkElement(matrix, 0, 0, 0, 0))
            allTestsPassed = false;
    }
    catch (...) {
        cout << "Expected: Valid matrix construction" << endl;
        cout << "Actual: Exception thrown" << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Set Element" << endl;
    Matrix matrix(2, 2);
    matrix.setElement(0, 0, Complex(1, 2));
    matrix.setElement(0, 1, Complex(3, 4));
    matrix.setElement(1, 0, Complex(5, 6));
    matrix.setElement(1, 1, Complex(7, 8));
    if (!checkElement(matrix, 0, 0, 1, 2))
        allTestsPassed = false;
    if (!checkElement(matrix, 0, 1, 3, 4))
        allTestsPassed = false;
    if (!checkElement(matrix, 1, 0, 5, 6))
        allTestsPassed = false;
    if (!checkElement(matrix, 1, 1, 7, 8))
        allTestsPassed = false;

    cout << "\nTesting Addition" << endl;
    Matrix first(2, 2);
    Matrix second(2, 2);
    first.setElement(0, 0, Complex(1, 2));
    first.setElement(0, 1, Complex(3, 4));
    first.setElement(1, 0, Complex(5, 6));
    first.setElement(1, 1, Complex(7, 8));
    second.setElement(0, 0, Complex(2, 1));
    second.setElement(0, 1, Complex(4, 3));
    second.setElement(1, 0, Complex(6, 5));
    second.setElement(1, 1, Complex(8, 7));
    Matrix sum = first.add(second);
    if (!checkElement(sum, 0, 0, 3, 3))
        allTestsPassed = false;
    if (!checkElement(sum, 0, 1, 7, 7))
        allTestsPassed = false;
    if (!checkElement(sum, 1, 0, 11, 11))
        allTestsPassed = false;
    if (!checkElement(sum, 1, 1, 15, 15))
        allTestsPassed = false;

    cout << "\nTesting Subtraction" << endl;
    Matrix difference = first.subtract(second);
    if (!checkElement(difference, 0, 0, -1, 1))
        allTestsPassed = false;
    if (!checkElement(difference, 0, 1, -1, 1))
        allTestsPassed = false;
    if (!checkElement(difference, 1, 0, -1, 1))
        allTestsPassed = false;
    if (!checkElement(difference, 1, 1, -1, 1))
        allTestsPassed = false;

    cout << "\nTesting Multiplication" << endl;
    Matrix multiplicationFirst(2, 2);
    Matrix multiplicationSecond(2, 2);
    multiplicationFirst.setElement(0, 0, Complex(1, 0));
    multiplicationFirst.setElement(0, 1, Complex(2, 0));
    multiplicationFirst.setElement(1, 0, Complex(3, 0));
    multiplicationFirst.setElement(1, 1, Complex(4, 0));
    multiplicationSecond.setElement(0, 0, Complex(5, 0));
    multiplicationSecond.setElement(0, 1, Complex(6, 0));
    multiplicationSecond.setElement(1, 0, Complex(7, 0));
    multiplicationSecond.setElement(1, 1, Complex(8, 0));
    Matrix product = multiplicationFirst.multiply(multiplicationSecond);
    if (!checkElement(product, 0, 0, 19, 0))
        allTestsPassed = false;
    if (!checkElement(product, 0, 1, 22, 0))
        allTestsPassed = false;
    if (!checkElement(product, 1, 0, 43, 0))
        allTestsPassed = false;
    if (!checkElement(product, 1, 1, 50, 0))
        allTestsPassed = false;

    cout << "\nTesting Multiplication with Complex Numbers" << endl;
    Matrix complexFirst(1, 1);
    Matrix complexSecond(1, 1);
    complexFirst.setElement(0, 0, Complex(1, 2));
    complexSecond.setElement(0, 0, Complex(3, 4));
    Matrix complexProduct = complexFirst.multiply(complexSecond);
    if (!checkElement(complexProduct, 0, 0, -5, 10))
        allTestsPassed = false;

    cout << "\nTesting Transpose" << endl;
    Matrix transposeInput(2, 3);
    transposeInput.setElement(0, 0, Complex(1, 0));
    transposeInput.setElement(0, 1, Complex(2, 0));
    transposeInput.setElement(0, 2, Complex(3, 0));
    transposeInput.setElement(1, 0, Complex(4, 0));
    transposeInput.setElement(1, 1, Complex(5, 0));
    transposeInput.setElement(1, 2, Complex(6, 0));
    Matrix transposed = transposeInput.transpose();
    if (!checkDimensions(transposed, 3, 2))
        allTestsPassed = false;
    if (!checkElement(transposed, 0, 0, 1, 0))
        allTestsPassed = false;
    if (!checkElement(transposed, 0, 1, 4, 0))
        allTestsPassed = false;
    if (!checkElement(transposed, 1, 0, 2, 0))
        allTestsPassed = false;
    if (!checkElement(transposed, 1, 1, 5, 0))
        allTestsPassed = false;
    if (!checkElement(transposed, 2, 0, 3, 0))
        allTestsPassed = false;
    if (!checkElement(transposed, 2, 1, 6, 0))
        allTestsPassed = false;

    cout << "\nTesting Determinant" << endl;
    Matrix determinantInput(2, 2);
    determinantInput.setElement(0, 0, Complex(4, 0));
    determinantInput.setElement(0, 1, Complex(7, 0));
    determinantInput.setElement(1, 0, Complex(2, 0));
    determinantInput.setElement(1, 1, Complex(6, 0));
    Complex determinant = determinantInput.determinant();
    if (
        fabs(determinant.getReal() - 10.0f) > 0.001f ||
        fabs(determinant.getImaginary()) > 0.001f
    ) {
        cout << "Expected: 10" << endl;
        cout << "Actual: " << determinant.getReal() << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Determinant of a Singular Matrix" << endl;
    Matrix singularMatrix(2, 2);
    singularMatrix.setElement(0, 0, Complex(1, 0));
    singularMatrix.setElement(0, 1, Complex(2, 0));
    singularMatrix.setElement(1, 0, Complex(2, 0));
    singularMatrix.setElement(1, 1, Complex(4, 0));
    Complex singularDeterminant = singularMatrix.determinant();
    if (
        fabs(singularDeterminant.getReal()) > 0.001f ||
        fabs(singularDeterminant.getImaginary()) > 0.001f
    ) {
        cout << "Expected: 0" << endl;
        cout << "Actual: " << singularDeterminant.getReal() << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Inverse" << endl;
    Matrix inverse = determinantInput.inverse();
    if (!checkElement(inverse, 0, 0, 0.6f, 0))
        allTestsPassed = false;
    if (!checkElement(inverse, 0, 1, -0.7f, 0))
        allTestsPassed = false;
    if (!checkElement(inverse, 1, 0, -0.2f, 0))
        allTestsPassed = false;
    if (!checkElement(inverse, 1, 1, 0.4f, 0))
        allTestsPassed = false;

    cout << "\nTesting Power" << endl;
    Matrix powerInput(2, 2);
    powerInput.setElement(0, 0, Complex(1, 0));
    powerInput.setElement(0, 1, Complex(2, 0));
    powerInput.setElement(1, 0, Complex(3, 0));
    powerInput.setElement(1, 1, Complex(4, 0));
    Matrix squared = powerInput.power(2);
    if (!checkElement(squared, 0, 0, 7, 0))
        allTestsPassed = false;
    if (!checkElement(squared, 0, 1, 10, 0))
        allTestsPassed = false;
    if (!checkElement(squared, 1, 0, 15, 0))
        allTestsPassed = false;
    if (!checkElement(squared, 1, 1, 22, 0))
        allTestsPassed = false;

    cout << "\nTesting Division" << endl;
    Matrix divisionFirst(2, 2);
    Matrix divisionSecond(2, 2);
    divisionFirst.setElement(0, 0, Complex(2, 0));
    divisionFirst.setElement(0, 1, Complex(4, 0));
    divisionFirst.setElement(1, 0, Complex(6, 0));
    divisionFirst.setElement(1, 1, Complex(8, 0));
    divisionSecond.setElement(0, 0, Complex(2, 0));
    divisionSecond.setElement(0, 1, Complex(0, 0));
    divisionSecond.setElement(1, 0, Complex(0, 0));
    divisionSecond.setElement(1, 1, Complex(2, 0));
    Matrix quotient = divisionFirst.divide(divisionSecond);
    if (!checkElement(quotient, 0, 0, 1, 0))
        allTestsPassed = false;
    if (!checkElement(quotient, 0, 1, 2, 0))
        allTestsPassed = false;
    if (!checkElement(quotient, 1, 0, 3, 0))
        allTestsPassed = false;
    if (!checkElement(quotient, 1, 1, 4, 0))
        allTestsPassed = false;

    cout << "\nTesting Invalid Matrix Dimensions" << endl;
    try {
        Matrix invalidMatrix(0, 2);
        cout << "Expected: Exception for invalid dimensions" << endl;
        cout << "Actual: Matrix created" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Invalid dimensions rejected successfully" << endl;
    }
    try {
        Matrix invalidMatrix(101, 2);
        cout << "Expected: Exception for dimensions greater than 100" << endl;
        cout << "Actual: Matrix created" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Dimensions greater than 100 rejected successfully" << endl;
    }

    cout << "\nTesting Invalid Element Position" << endl;
    try {
        matrix.getElement(2, 0);
        cout << "Expected: Exception for invalid element position" << endl;
        cout << "Actual: Element returned" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Invalid element position rejected successfully" << endl;
    }
    try {
        matrix.setElement(0, 2, Complex(1, 0));
        cout << "Expected: Exception for invalid element position" << endl;
        cout << "Actual: Element updated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Invalid element position rejected successfully" << endl;
    }

    cout << "\nTesting Addition with Different Dimensions" << endl;
    try {
        Matrix invalidResult = first.add(transposeInput);
        cout << "Expected: Exception for different dimensions" << endl;
        cout << "Actual: Addition completed" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout 
            << "Addition with different dimensions rejected successfully" 
            << endl;
    }

    cout << "\nTesting Subtraction with Different Dimensions" << endl;
    try {
        Matrix invalidResult = first.subtract(transposeInput);
        cout << "Expected: Exception for different dimensions" << endl;
        cout << "Actual: Subtraction completed" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout 
            << "Subtraction with different dimensions rejected successfully" 
            << endl;
    }

    cout << "\nTesting Multiplication with Invalid Dimensions" << endl;
    try {
        Matrix invalidResult = first.multiply(transposeInput.transpose());
        cout 
            << "Expected: Exception for invalid multiplication dimensions" 
            << endl;
        cout << "Actual: Multiplication completed" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout 
            << "Invalid multiplication dimensions rejected successfully" 
            << endl;
    }

    cout << "\nTesting Determinant of a Non-Square Matrix" << endl;
    try {
        transposeInput.determinant();
        cout << "Expected: Exception for non-square matrix" << endl;
        cout << "Actual: Determinant calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout 
            << "Determinant of non-square matrix rejected successfully" 
            << endl;
    }

    cout << "\nTesting Inverse of a Non-Square Matrix" << endl;
    try {
        transposeInput.inverse();
        cout << "Expected: Exception for non-square matrix" << endl;
        cout << "Actual: Inverse calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Inverse of non-square matrix rejected successfully" << endl;
    }

    cout << "\nTesting Inverse of a Singular Matrix" << endl;
    try {
        singularMatrix.inverse();
        cout << "Expected: Exception for singular matrix" << endl;
        cout << "Actual: Inverse calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Inverse of singular matrix rejected successfully" << endl;
    }

    cout << "\nTesting Power with Invalid Exponent" << endl;
    try {
        powerInput.power(0);
        cout << "Expected: Exception for zero exponent" << endl;
        cout << "Actual: Power calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Zero exponent rejected successfully" << endl;
    }

    try {
        powerInput.power(-2);
        cout << "Expected: Exception for negative exponent" << endl;
        cout << "Actual: Power calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Negative exponent rejected successfully" << endl;
    }

    cout << "\nTesting Power of a Non-Square Matrix" << endl;
    try {
        transposeInput.power(2);
        cout << "Expected: Exception for non-square matrix" << endl;
        cout << "Actual: Power calculated" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Power of non-square matrix rejected successfully" << endl;
    }

    cout << "\nTesting Division by a Non-Square Matrix" << endl;
    try {
        first.divide(transposeInput);
        cout << "Expected: Exception for non-square second matrix" << endl;
        cout << "Actual: Division completed" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Division by non-square matrix rejected successfully" << endl;
    }

    cout << "\nTesting Division by a Singular Matrix" << endl;
    try {
        first.divide(singularMatrix);
        cout << "Expected: Exception for singular second matrix" << endl;
        cout << "Actual: Division completed" << endl;
        allTestsPassed = false;
    }
    catch (...) {
        cout << "Division by singular matrix rejected successfully" << endl;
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
    const Matrix& matrix,
    int row,
    int column,
    float expectedReal,
    float expectedImaginary
) {
    try {
        Complex value = matrix.getElement(row, column);

        if (
            round(value.getReal() * 10000) !=
            round(expectedReal * 10000) ||
            round(value.getImaginary() * 10000) !=
            round(expectedImaginary * 10000)
        ) {
            cout << "Expected: " << expectedReal;
            if (expectedImaginary >= 0)
                cout << "+";
            cout << expectedImaginary << "i" << endl;

            cout << "Actual: " << value.getReal();
            if (value.getImaginary() >= 0)
                cout << "+";
            cout << value.getImaginary() << "i" << endl;

            cout << "Position: (" << row << ", " << column << ")" << endl;
            return false;
        }
    }
    catch (...) {
        cout 
            << "Expected: Valid element at (" 
            << row 
            << ", " 
            << column << ")" 
            << endl;
        cout << "Actual: Exception thrown" << endl;
        return false;
    }

    return true;
}

bool checkDimensions(
    const Matrix& matrix,
    int expectedRows,
    int expectedColumns
) {
    if (
        matrix.getRows() != expectedRows ||
        matrix.getColumns() != expectedColumns
    ) {
        cout 
            << "Expected dimensions: " 
            << expectedRows 
            << " x " 
            << expectedColumns 
            << endl;
        cout 
            << "Actual dimensions: " 
            << matrix.getRows() 
            << " x " 
            << matrix.getColumns() 
            << endl;
        return false;
    }

    return true;
}
