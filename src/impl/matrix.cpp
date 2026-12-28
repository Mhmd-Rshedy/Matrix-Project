/**
 * Created By:
 *              -  Ahmed Mohamed Zaki Mohamed 2400185
 *              - Mostafa Mohamed Sayed Shaaban 2400790
 *              - Abdelrahman Sameh Hassan 2400797
 */

#include "../interface/matrix.h"
#include <iostream>

using namespace std;

Matrix::Matrix(int r, int c) {
    if (r <= 0 || c <= 0 || r > 100 || c > 100) {
        throw runtime_error("Invalid matrix dimensions");
    }

    rows = r;
    columns = c;
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getColumns() const {
    return columns;
}

Complex Matrix::getElement(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= columns) {
        throw runtime_error("Invalid matrix position");
    }

    return elements[r][c];
}

void Matrix::setElement(int r, int c, Complex value) {
    if (r < 0 || r >= rows || c < 0 || c >= columns) {
        throw runtime_error("Invalid matrix position");
    }

    elements[r][c] = value;
}

void Matrix::display() const {
    cout << "[";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            elements[i][j].display();

            if (j < columns - 1) {
                cout << " ";
            }
        }

        if (i < rows - 1) {
            cout << "; ";
        }
    }

    cout << "]" << endl;
}

Matrix Matrix::add(const Matrix& other) const {
    if (rows != other.rows || columns != other.columns) {
        throw runtime_error("Matrix dimensions do not match");
    }

    Matrix result(rows, columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            result.elements[i][j] =
                elements[i][j].add(other.elements[i][j]);
        }
    }

    return result;
}

Matrix Matrix::subtract(const Matrix& other) const {
    if (rows != other.rows || columns != other.columns) {
        throw runtime_error("Matrix dimensions do not match");
    }

    Matrix result(rows, columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            result.elements[i][j] =
                elements[i][j].subtract(other.elements[i][j]);
        }
    }

    return result;
}

Matrix Matrix::multiply(const Matrix& other) const {
    if (columns != other.rows) {
        throw runtime_error("Invalid dimensions for multiplication");
    }

    Matrix result(rows, other.columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.columns; j++) {
            Complex sum;

            for (int k = 0; k < columns; k++) {
                Complex product =
                    elements[i][k].multiply(other.elements[k][j]);

                sum = sum.add(product);
            }

            result.elements[i][j] = sum;
        }
    }

    return result;
}

Matrix Matrix::divide(const Matrix& other) const {
    if (other.rows != other.columns) {
        throw runtime_error("Second matrix must be square");
    }

    return multiply(other.inverse());
}

Matrix Matrix::power(int exponent) const {
    if (rows != columns) {
        throw runtime_error("Power requires a square matrix");
    }

    if (exponent <= 0) {
        throw runtime_error("Power must be positive");
    }

    Matrix result(rows, columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (i == j) {
                result.elements[i][j] = Complex(1.0f, 0.0f);
            } else {
                result.elements[i][j] = Complex(0.0f, 0.0f);
            }
        }
    }

    for (int i = 0; i < exponent; i++) {
        result = result.multiply(*this);
    }

    return result;
}

Matrix Matrix::transpose() const {
    Matrix result(columns, rows);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            result.elements[j][i] = elements[i][j];
        }
    }

    return result;
}

Complex Matrix::determinant() const {
    if (rows != columns) {
        throw runtime_error("Determinant requires a square matrix");
    }

    Complex temp[100][100];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            temp[i][j] = elements[i][j];
        }
    }

    Complex result(1.0f, 0.0f);
    int sign = 1;

    for (int i = 0; i < rows; i++) {
        int pivotRow = i;

        for (int j = i + 1; j < rows; j++) {
            if (temp[j][i].magnitudeSquared() >
                temp[pivotRow][i].magnitudeSquared()) {
                pivotRow = j;
            }
        }

        int roundedMagnitude = 
            round(sqrt(temp[pivotRow][i].magnitudeSquared()) * 10000.0f);
        if (roundedMagnitude == 0) {
            return Complex(0.0f, 0.0f);
        }

        if (pivotRow != i) {
            for (int j = 0; j < columns; j++) {
                Complex tempValue = temp[i][j];
                temp[i][j] = temp[pivotRow][j];
                temp[pivotRow][j] = tempValue;
            }

            sign = -sign;
        }

        Complex pivot = temp[i][i];
        result = result.multiply(pivot);

        for (int j = i + 1; j < rows; j++) {
            Complex factor = temp[j][i].divide(pivot);

            for (int k = i; k < columns; k++) {
                Complex value = factor.multiply(temp[i][k]);

                temp[j][k] = temp[j][k].subtract(value);
            }
        }
    }

    if (sign == -1) {
        result = Complex(0.0f, 0.0f).subtract(result);
    }

    return result;
}

Matrix Matrix::inverse() const {
    if (rows != columns) {
        throw runtime_error("Inverse requires a square matrix");
    }

    Complex left[100][100];
    Complex right[100][100];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            left[i][j] = elements[i][j];

            if (i == j) {
                right[i][j] = Complex(1.0f, 0.0f);
            } else {
                right[i][j] = Complex(0.0f, 0.0f);
            }
        }
    }

    for (int i = 0; i < rows; i++) {
        int pivotRow = i;

        for (int j = i + 1; j < rows; j++) {
            if (left[j][i].magnitudeSquared() >
                left[pivotRow][i].magnitudeSquared()) {
                pivotRow = j;
            }
        }

        int roundedMagnitude = 
            round(sqrt(left[pivotRow][i].magnitudeSquared()) * 10000.0f);
        if (roundedMagnitude == 0) {
            throw runtime_error("Matrix has no inverse");
        }

        if (pivotRow != i) {
            for (int j = 0; j < columns; j++) {
                Complex temp = left[i][j];
                left[i][j] = left[pivotRow][j];
                left[pivotRow][j] = temp;

                temp = right[i][j];
                right[i][j] = right[pivotRow][j];
                right[pivotRow][j] = temp;
            }
        }

        Complex pivot = left[i][i];

        for (int j = 0; j < columns; j++) {
            left[i][j] = left[i][j].divide(pivot);
            right[i][j] = right[i][j].divide(pivot);
        }

        for (int j = 0; j < rows; j++) {
            if (j != i) {
                Complex factor = left[j][i];

                for (int k = 0; k < columns; k++) {
                    Complex leftValue = factor.multiply(left[i][k]);
                    left[j][k] = left[j][k].subtract(leftValue);

                    Complex rightValue = factor.multiply(right[i][k]);
                    right[j][k] = right[j][k].subtract(rightValue);
                }
            }
        }
    }

    Matrix result(rows, columns);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            result.elements[i][j] = right[i][j];
        }
    }

    return result;
}
