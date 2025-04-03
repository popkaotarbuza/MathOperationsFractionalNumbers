#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>

using namespace std;

// Перечисление типов узлов (число или операция)
enum LongFloatNumberPart {
    IntegerPart,        // Целая часть
    FractionalPart,     // Остаточная часть
};

class LongFloatNumber {
public:
    // Конструктор для числа (операнд)
    LongFloatNumber(const string& value);
    LongFloatNumber();

    //// Конструктор для операции (+, -, *, /, ^)
    //LongFloatNumber(LongFloatNumber* leftOperand, LongFloatNumber* rightOperand, LongFloatNumber type);

    // Геттеры для полей
    
    string getValue() const;
    /*LongFloatNumber* getLeft() const { return leftOperand; }
    LongFloatNumber* getRight() const { return rightOperand; }*/

    LongFloatNumber operator+(const LongFloatNumber& addends) const;
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;
    LongFloatNumber operator*(const LongFloatNumber& factors) const;
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;
    LongFloatNumber operator^(const LongFloatNumber& exponent) const;

private:
    LongFloatNumberPart part;
    string partValue;              

    LongFloatNumber* leftOperand;
    LongFloatNumber* rightOperand;
};

#endif // LONGFLOATNUMBER_H
