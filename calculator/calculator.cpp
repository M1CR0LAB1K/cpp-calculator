#include <iostream>
#include <string>
#include <cmath>
#include "calculator.h"

using Number = double;
using namespace std;

bool ReadNumber(Number& result) {
    if (!(cin >> result)) {
        cerr << "Error: Numeric operand expected";
        return false;
    }
    return true;
}

bool RunCalculatorCycle() {
    Number current = 0; // Текущее значение
    Number operand = 0;
    Number memory = 0;
    bool hasMemory = false;
    string command;

    if (!ReadNumber(current)) {
        return false;
    }

    while (true) {
        if (cin >> command) {
            if (command == "q") {
                return true;
            }

            if (command == "+") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current += operand;
                continue;
            }

            if (command == "-") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current -= operand;
                continue;
            }

            if (command == "*") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current *= operand;
                continue;
            }

            if (command == "/") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current /= operand;
                continue;
            }

            if (command == "**") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current = pow(current, operand);
                continue;
            }

            if (command == "=") {
                cout << current << endl;
                continue;
            }

            if (command == "s") {
                hasMemory = true;
                memory = current;
                continue;
            }

            if (command == "l") {
                if (!hasMemory) {
                    cerr << "Error: Memory is empty";
                    return false;
                }
                current = memory;
                continue;
            }

            if (command == "c") {
                current = 0;
                continue;
            }

            if (command == ":") {
                if (!ReadNumber(operand)) {
                    return false;
                }
                current = operand;
                continue;
            }

            cerr << "Error: Unknown token " << command;
            return false;
        }

        return false;
    }
}