#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>  // Для setw и setfill

using namespace std;

enum LongFloatNumberPart {
    IntegerPart,        // Целая часть
    FractionalPart     // Остаточная часть
};

class LongFloatNumber {
public:
    LongFloatNumber() {};

    // Конструктор для парсинга входной строки
    LongFloatNumber(const string& inputStr);

    vector<int> convertOperandStringToVector(const string& str, const int& lenOp, const int& lenFractPartOp) const;

    // Перегруженные операторы математических операций над дробными числами
    LongFloatNumber operator+(const LongFloatNumber& addends) const;
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;
    LongFloatNumber operator*(const LongFloatNumber& factors) const;
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;
    LongFloatNumber operator^(const LongFloatNumber& exponent) const;
    LongFloatNumber& operator=(const LongFloatNumber& other);

    friend std::ostream& operator<<(std::ostream& os, const LongFloatNumber& obj) {
        os << obj.resultNumber; // Выводим строковое представление объекта
        return os;
    }

    // Преобразование вектора в строку для вывода
    string convertResultVectorToString(const vector<int>& vec) const;

    LongFloatNumber resultExpr(const string& inputStr);
    

private:
    const int base = 1000 * 1000 * 1000; // базовый множитель
    int baseLen = 9;                    // соответственно цифр будет в блоке

    string resultNumber = "";       // строка для записи результата операции

    string leftOperand = "";        // левый операнд исходного выражения
    string rightOperand = "";       // правый операнд исходного выражения 
    string typeOfOperation = "";    // тип операции
    size_t lenLeft = 0;             // длина строки левого операнда
    size_t lenRight = 0;            // длина строки левого операнда

    size_t pointOfLeftOp = 0;
    size_t pointOfRightOp = 0;

    size_t differenceFractionalPartsOperands = 0;
};

#endif // LONGFLOATNUMBER_H
