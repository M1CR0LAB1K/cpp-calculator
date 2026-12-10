#include "calculator.h"

#include <cmath>

void Calculator::Set(Number number) {
    current_value_ = number;
}

Number Calculator::GetNumber() const {
    return current_value_;
}

void Calculator::Add(Number operand) {
    current_value_ += operand;
}

void Calculator::Sub(Number operand) {
    current_value_ -= operand;
}

void Calculator::Mul(Number operand) {
    current_value_ *= operand;
}

void Calculator::Div(Number operand) {
    current_value_ /= operand;
}

void Calculator::Pow(Number exponent) {
    current_value_ = std::pow(current_value_, exponent);
}
