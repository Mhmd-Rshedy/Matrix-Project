/**
 * Created By: Mohammed Mahmoud Mohammed Morsy Al-Rashedy
 * Id: 2401675
 */

#pragma once
#include "complex.h"

class Matrix {
private:
    int rows;
    int columns;
    Complex elements[100][100];

public:
    Matrix(int r, int c);

    int getRows() const;
    int getColumns() const;

    Complex getElement(int r, int c) const;
    void setElement(int r, int c, Complex value);

    void display() const;

    Matrix add(const Matrix& other) const;
    Matrix subtract(const Matrix& other) const;
    Matrix multiply(const Matrix& other) const;

    Matrix transpose() const;

    Complex determinant() const;
    Matrix inverse() const;

    Matrix power(int exponent) const;
    Matrix divide(const Matrix& other) const;
};
