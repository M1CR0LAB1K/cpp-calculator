#pragma once

using Number = double;

class Calculator {
public:
    void Set(Number number);
    Number GetNumber() const;

    void Add(Number operand);
    void Sub(Number operand);
    void Mul(Number operand);
    void Div(Number operand);
    void Pow(Number exponent);

private:
    Number current_value_ = 0;
};
