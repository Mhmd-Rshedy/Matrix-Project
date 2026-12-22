/**
 * Created By: Mohammed Mahmoud Mohammed Morsy Al-Rashedy
 * Id: 2401675
 */

#include "interface/complex.h"
#include "interface/matrix.h"
#include "interface/parser.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    try {
        MatrixParser parser;

        string firstInput;
        string operation;
        string secondInput;

        getline(cin, firstInput);
        Matrix firstMatrix = parser.parse(firstInput);

        getline(cin, operation);

        if (operation.length() != 1) {
            throw runtime_error("Invalid operator");
        }

        switch (operation[0]) {

            case '+': {
                getline(cin, secondInput);

                Matrix secondMatrix = parser.parse(secondInput);
                Matrix result = firstMatrix.add(secondMatrix);

                result.display();
                break;
            }

            case '-': {
                getline(cin, secondInput);

                Matrix secondMatrix = parser.parse(secondInput);
                Matrix result = firstMatrix.subtract(secondMatrix);

                result.display();
                break;
            }

            case '*': {
                getline(cin, secondInput);

                Matrix secondMatrix = parser.parse(secondInput);
                Matrix result = firstMatrix.multiply(secondMatrix);

                result.display();
                break;
            }

            case '/': {
                getline(cin, secondInput);

                Matrix secondMatrix = parser.parse(secondInput);
                Matrix result = firstMatrix.divide(secondMatrix);

                result.display();
                break;
            }

            case '^': {
                string powerInput;
                getline(cin, powerInput);

                stringstream powerStream(powerInput);

                int exponent;
                char extraCharacter;

                if (!(powerStream >> exponent) ||
                    (powerStream >> extraCharacter) ||
                    exponent <= 0) {
                    throw runtime_error("Invalid power");
                }

                Matrix result = firstMatrix.power(exponent);

                result.display();
                break;
            }

            case 'T': {
                Matrix result = firstMatrix.transpose();

                result.display();
                break;
            }

            case 'D': {
                Complex determinant = firstMatrix.determinant();

                determinant.display();
                cout << endl;
                break;
            }

            case 'I': {
                Matrix result = firstMatrix.inverse();

                result.display();
                break;
            }

            default:
                throw runtime_error("Invalid operator");
        }
    }
    catch (...) {
        cout << "ERROR" << endl;
        return 1;
    }

    return 0;
}
