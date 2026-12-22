/**
 * Created By: Abdullah Rajab Abdullah Rajab
 * Id: 2401661
 */

#include "../src/interface/complex.h"
#include <iostream>

using namespace std;

int main() {
    bool allTestsPassed = true;

    Complex a(4.0f, 3.0f);
    Complex b(2.0f, 1.0f);

    cout << "Testing Constructors and Getters" << endl;
    if (a.getReal() != 4.0f || a.getImaginary() != 3.0f) {
        cout << "Expected: (4, 3)" << endl;
        cout 
            << "Actual: (" 
            << a.getReal() 
            << ", " 
            << a.getImaginary() 
            << ")" 
            << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Magnitude Squared" << endl;
    if (a.magnitudeSquared() != 25.0f) {
        cout << "Expected: 25" << endl;
        cout << "Actual: " << a.magnitudeSquared() << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Addition" << endl;
    Complex sum = a.add(b);
    if (sum.getReal() != 6.0f || sum.getImaginary() != 4.0f) {
        cout << "Expected: 6+4i" << endl;
        cout << "Actual: ";
        sum.display();
        cout << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Subtraction" << endl;
    Complex difference = a.subtract(b);
    if (difference.getReal() != 2.0f || difference.getImaginary() != 2.0f) {
        cout << "Expected: 2+2i" << endl;
        cout << "Actual: ";
        difference.display();
        cout << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Multiplication" << endl;
    Complex product = a.multiply(b);
    if (product.getReal() != 5.0f || product.getImaginary() != 10.0f) {
        cout << "Expected: 5+10i" << endl;
        cout << "Actual: ";
        product.display();
        cout << endl;
        allTestsPassed = false;
    }

    cout << "\nTesting Division" << endl;
    Complex quotient = a.divide(b);
    if (quotient.getReal() != 2.2f || quotient.getImaginary() != 0.4f) {
        cout << "Expected: 2.2+0.4i" << endl;
        cout << "Actual: ";
        quotient.display();
        cout << endl;
        allTestsPassed = false;
    }


    cout << "\nTesting Division By Zero" << endl;
    Complex zero(0.0f, 0.0f);
    try {
        a.divide(zero).getReal();
        cout << "Expected: Division by zero exception" << endl;
        cout << "Actual: No exception thrown" << endl;
        allTestsPassed = false;
    } catch(...) {
        cout << "Zero devision rejected successfully";
    }

    if (allTestsPassed) {
        cout << "\nALL TESTS PASSED" << endl;
    }
    else {
        cout << "\nSOME TESTS FAILED" << endl;
    }

    return 0;
}
