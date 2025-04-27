#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>
#include <sstream>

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
    LongFloatNumber operator^(const int& exponent) const;
    LongFloatNumber& operator=(const LongFloatNumber& other);
    bool operator<=(const LongFloatNumber& other) const;

    vector<int> getOperand() const;               //Геттер для значения операнда

private:
    const int base = 1000 * 1000 * 1000;          // базовый множитель

    vector<int> operand;                          // Значение операнда, представленного в виде вектора
};

#endif // LONGFLOATNUMBER_H