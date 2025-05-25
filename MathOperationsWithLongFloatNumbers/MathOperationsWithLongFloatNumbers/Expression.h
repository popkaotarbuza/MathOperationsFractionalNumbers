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
	Subtraction,								// Операция вычитания
	Multiplication,								// Операция умножения
	Division,									// Операция деления
	Exponentiation								// Операция возведения в степень
};

class Expression
{
public:
	Expression(const string& inputStr);			// Конструктор для парсинга строки выражения

	string calculateExpr();						// Метод для вычисления выражения
	int compareOperands();						// Метод для сравнения дробных чисел
	bool isFloatNumberValid(const string& operand); // Метод для валидации дробного числа

	// Геттеры для получения типа и атрибута ошибки
	ErrorType getErrorType() const;
	string getErrorAttribute() const;

	// Геттеры для тестов
	ExpressionType getTypeOper() const {
		return this->typeOper;
	}
	string getFirstOperand() const {
		return this->firstOperand;
	}
	string getSecondOperand() const {
		return this->secondOperand;
	}
	int getPrecision() const {
		return this->precision;
	}

private:
	ExpressionType typeOper;					// Тип операции

	string valOper = "";						// Значение операции

	string firstOperand = "";					// Значение левого операнда
	string secondOperand = "";					// Значение правого операнда

	int precision = 0;
	bool isFirstOpNegative = false;
	bool isSecondOpNegative = false;

	ErrorType errorType;						// Тип ошибки
	string errorAttribute;						// Значение атрибута ошибки

	// Словарь операций
	map<string, ExpressionType> operation_dict{
		{"+", Addition},
		{"-", Subtraction},
		{"*", Multiplication},
		{"/", Division},
		{"^", Exponentiation}
	};
};

#endif // EXPRESSION_H