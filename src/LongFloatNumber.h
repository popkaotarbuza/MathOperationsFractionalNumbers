#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>  // Для setw и setfill

using namespace std;

class LongFloatNumber {
public:
    LongFloatNumber() {};

    LongFloatNumber(const string& inputStr);

    // Перегруженные операторы математических операций над дробными числами
    LongFloatNumber operator+(const LongFloatNumber& addends) const;
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;
    LongFloatNumber operator*(const LongFloatNumber& factors) const;
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;
    LongFloatNumber operator^(const int& exponent) const;
    LongFloatNumber& operator=(const LongFloatNumber& other);
    bool operator<=(const LongFloatNumber& other) const;

    vector<int> operand;

private:
    const int base = 1000 * 1000 * 1000; // базовый множитель
};

#endif // LONGFLOATNUMBER_H