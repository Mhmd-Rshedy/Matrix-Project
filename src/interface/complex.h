/**
 * Created By: Mohammed Mahmoud Mohammed Morsy Al-Rashedy
 * Id: 2401675
 */

#pragma once

class Complex {
private:
    float real;
    float imaginary;

public:
    Complex();
    Complex(float r, float i);

    float getReal() const;
    float getImaginary() const;

    float magnitudeSquared() const;

    Complex add(const Complex& other) const;
    Complex subtract(const Complex& other) const;
    Complex multiply(const Complex& other) const;
    Complex divide(const Complex& other) const;

    void display() const;
};
