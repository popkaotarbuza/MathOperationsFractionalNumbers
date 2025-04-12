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
	//Expression() {};
	Expression(const string &inputStr);

	string calculateExpr();

private:
	ExpressionType operation;

	int pointIndexStrFromEnd = 0;

	string typeOfOperation = "";

	LongFloatNumber leftOperand;
	LongFloatNumber rightOperand;

	int exponent = 0;
};

#endif // EXPRESSION_H