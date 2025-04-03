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
    LongFloatNumber() {};
    LongFloatNumber(const string& value) {};
    LongFloatNumber(LongFloatNumberPart part);

    //// Конструктор для операции (+, -, *, /, ^)
    //LongFloatNumber(LongFloatNumber* leftOperand, LongFloatNumber* rightOperand, LongFloatNumber type);
    
    void parseInputString(const string& inputStr);
    string getSubstr(const string& str, const int start, const int end);

    LongFloatNumber operator+(const LongFloatNumber& addends) const;
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;
    LongFloatNumber operator*(const LongFloatNumber& factors) const;
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;
    LongFloatNumber operator^(const LongFloatNumber& exponent) const;

    string pullExpr(const string& inputStr);

private:
    LongFloatNumberPart part;
    //string partValue;              

    /*LongFloatNumber* leftOperand;
    LongFloatNumber* rightOperand;*/
};

#endif // LONGFLOATNUMBER_H
