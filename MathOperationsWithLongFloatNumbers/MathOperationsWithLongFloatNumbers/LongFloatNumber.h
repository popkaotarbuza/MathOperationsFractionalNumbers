#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

class LongFloatNumber {
public:
    LongFloatNumber() {};                         // Конструктор по умолчанию

    LongFloatNumber(const string& inputOperand);  // Конструктор для парсинга операнда из строки в вектор

    // Перегруженные операторы математических операций над дробными числами
    LongFloatNumber operator+(const LongFloatNumber& addends) const;
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;
    LongFloatNumber operator*(const LongFloatNumber& factors) const;
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;
    LongFloatNumber operator^(const LongFloatNumber& exponent) const;
    LongFloatNumber& operator=(const LongFloatNumber& other);

    string vectorToString(const LongFloatNumber& input) const;

    void setPrecision(const int& precision);
    string getResult() const;               //Геттер для значения операнда

private:
    string resultStr;                       // Значение операнда, представленного в виде строки
    int precision = 0;

    vector<int> FractPart;
    vector<int> IntPart;
};

#endif // LONGFLOATNUMBER_H