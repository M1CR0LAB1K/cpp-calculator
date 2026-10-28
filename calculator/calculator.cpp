#include <iostream>
#include <string>
#include <cmath>
#include "calculator.h"

using namespace std;

bool ReadNumber(Number& result) {
    if (!(cin >> result)) {
        cerr << "Error: Numeric operand expected";
        return false;
    }
    return true;
}

bool RunCalculatorCycle() {
    Number current_value = 0; // Текущее значение
    Number operand = 0;
    Number memory = 0;
    bool has_memory = false;
    string command;

    if (!ReadNumber(current_value)) {
        return false;
    }

    while (cin >> command) {
        if (command == "q") {
            return true;
        }

        if (command == "+") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value += operand;
            continue;
        }

        if (command == "-") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value -= operand;
            continue;
        }

        if (command == "*") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value *= operand;
            continue;
        }

        if (command == "/") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value /= operand;
            continue;
        }

        if (command == "**") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value = pow(current_value, operand);
            continue;
        }

        if (command == "=") {
            cout << current_value << endl;
            continue;
        }

        if (command == "s") {
            has_memory = true;
            memory = current_value;
            continue;
        }

        if (command == "l") {
            if (!has_memory) {
                cerr << "Error: Memory is empty";
                return false;
            }
            current_value = memory;
            continue;
        }

        if (command == "c") {
            current_value = 0;
            continue;
        }

        if (command == ":") {
            if (!ReadNumber(operand)) {
                return false;
            }
            current_value = operand;
            continue;
        }

        cerr << "Error: Unknown token " << command;
        return false;
    }

    return false;
}