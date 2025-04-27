#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <iostream>
#include <vector>
#include <sstream>
#include <map>
#include "LongFloatNumber.h"
#include "Error.h"

using namespace std;

enum ExpressionType {
	Unknown,									// Неизвестная операция
	Addition,									// Операция сложения
	Substraction,								// Операция вычитания
	Multiplication,								// Операция умножения
	Division,									// Операция деления
	Exponentation								// Операция возведения в степень
};

class Expression
{
public: 
	Expression(const string &inputStr);			// Конструктор для парсинга строки выражения

	string calculateExpr();						// Метод для вычисления результата выражения

	// Геттеры для типа ошибки и ее аттрибута
	ErrorType getErrorType() const;
	string getErrorAttribute() const;   

private:
	ExpressionType typeOper;					// Тип операции

	int pointIndexStrFromEnd = 0;				// Индекс запятой в строке с конца

	string valOper = "";						// Значение операции

	LongFloatNumber leftOperand;				// Значение левого операнда
	LongFloatNumber rightOperand;				// Значение правого операнда

	int exponent = 0;							// Значение показателя степени

	ErrorType errorType;						// Тип ошибки
	string errorAttribute;						// Аттрибут ошибки
};

#endif // EXPRESSION_H