/**
 * Created By: Abdullah Rajab Abdullah Rajab
 * Id: 2401661
 */

#include "../interface/complex.h"
#include <stdexcept>
#include <iostream>

using namespace std;

Complex::Complex() {
    real = 0.0f;
    imaginary = 0.0f;
}

Complex::Complex(float r, float i) {
    real = r;
    imaginary = i;
}

float Complex::getReal() const {
    return real;
}

float Complex::getImaginary() const {
    return imaginary;
}

/**
 * Z = a + bi
 * |Z|^2 = a^2 + b^2
 */
float Complex::magnitudeSquared() const {
    return real * real + imaginary * imaginary;
}

Complex Complex::add(const Complex& other) const {
    return Complex(
        real + other.real,
        imaginary + other.imaginary
    );
}

Complex Complex::subtract(const Complex& other) const {
    return Complex(
        real - other.real,
        imaginary - other.imaginary
    );
}

/**
 * A  = a + bi
 * B  = c + di
 * AB = (a + bi)(c + di) = ac + adi + bci + bdi^2 = (ac - bd) + (ad + bc)i
 *      
 */
Complex Complex::multiply(const Complex& other) const {
    float newReal = real * other.real - imaginary * other.imaginary;
    float newImaginary = real * other.imaginary + imaginary * other.real;

    return Complex(newReal, newImaginary);
}

/**
 * A = a + bi
 * B = c + di
 * A / B = (a + bi) / (c + di)
 *       = [(a + bi)(c - di)] / [(c + di)(c - di)]
 *       = [(ac + bd) + (bc - ad)i] / (c^2 + d^2)
 *       = (ac + bd) / (c^2 + d^2) + [(bc - ad) / (c^2 + d^2)]i
 */
Complex Complex::divide(const Complex& other) const {
    float denominator =
        other.real * other.real +
        other.imaginary * other.imaginary;

    if (denominator == 0.0f) {
        throw runtime_error("Division by zero");
    }

    float newReal =
        (real * other.real + imaginary * other.imaginary) / denominator;

    float newImaginary =
        (imaginary * other.real - real * other.imaginary) / denominator;

    return Complex(newReal, newImaginary);
}

void Complex::display() const {
    if (real != 0.0f) {
        cout << real;
    }

    if (imaginary != 0.0f) {
        if (real != 0.0f && imaginary > 0.0f) {
            cout << "+";
        }

        cout << imaginary << "i";
    }

    if (real == 0.0f && imaginary == 0.0f) {
        cout << "0";
    }
}
