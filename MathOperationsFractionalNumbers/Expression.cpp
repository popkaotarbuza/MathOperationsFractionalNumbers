#include "Expression.h"
#include "Error.h"

Expression::Expression(const string& inputStr) {
	int firstSpace = inputStr.find(' ');
	int secondSpace = inputStr.rfind(' ');

	string leftOperandStr = inputStr.substr(0, firstSpace);
	string rightOperandStr = inputStr.substr(firstSpace + 1, secondSpace - firstSpace - 1);

	int lenLeft = leftOperandStr.length();
	int lenRight = rightOperandStr.length();

	int pointOfLeftOp = leftOperandStr.find('.');
	int pointOfRightOp = rightOperandStr.find('.');

	if (lenLeft - pointOfLeftOp < lenRight - pointOfRightOp) {
		int differenceFractionalPartsOperands = (lenRight - pointOfRightOp) - (lenLeft - pointOfLeftOp);
		leftOperandStr.append(differenceFractionalPartsOperands, '0');
		lenLeft += differenceFractionalPartsOperands;
	}
	else {
		int differenceFractionalPartsOperands = (lenLeft - pointOfLeftOp) - (lenRight - pointOfRightOp);
		rightOperandStr.append(differenceFractionalPartsOperands, '0');
		lenRight += differenceFractionalPartsOperands;
	}

	pointIndexStr = max(pointOfLeftOp, pointOfRightOp);

	leftOperand = LongFloatNumber(leftOperandStr);
	rightOperand = LongFloatNumber(rightOperandStr);

	typeOfOperation = inputStr.substr(secondSpace + 1, (inputStr.length() - firstSpace));

	map<string, ExpressionType> operation_dict;
	operation_dict["+"]= Addition;
	operation_dict["-"] = Substraction;
	operation_dict["*"] = Multiplication;
	operation_dict["/"] = Division;
	operation_dict["^"] = Exponentation;

	auto it = (operation_dict.find(typeOfOperation));
	if (it == operation_dict.end())
		ExpressionType operation = Unknown;
	else
		ExpressionType operation = it->second;
}

LongFloatNumber Expression::calculateExpr() {
	LongFloatNumber result;

	switch(operation) {
	case Addition:
		result = leftOperand + rightOperand;
		break;
	case Substraction:
		result = leftOperand - rightOperand;
		break;
	case Multiplication:
		result = leftOperand * rightOperand;
		break;
	case Division:
		result = leftOperand / rightOperand;
		break;
	case Exponentation:
		result = leftOperand ^ rightOperand;
		break;
	case Unknown:
		Error error(UnsupportedOperator, typeOfOperation);
		error.getErrorMessage(error.errorType, error.errorAttribute);
		break;
	}

	return result;
}
