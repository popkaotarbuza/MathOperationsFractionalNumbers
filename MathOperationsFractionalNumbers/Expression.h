#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <iostream>
#include <vector>
#include <sstream>
#include <map>
#include "LongFloatNumber.h"

using namespace std;

enum ExpressionType {
	Addition,
	Substraction,
	Multiplication,
	Division,
	Exponentation,
	Unknown
};

class Expression
{
public: 
	Expression() {};
	// Конструктор для парсинга входной строки
	Expression(const string &inputStr);

	LongFloatNumber calculateExpr();

	int pointIndexStr = 0;
private:
	string typeOfOperation = "";
	enum ExpressionType operation = Addition;

	LongFloatNumber leftOperand;
	LongFloatNumber rightOperand;
};

#endif // EXPRESSION_H
