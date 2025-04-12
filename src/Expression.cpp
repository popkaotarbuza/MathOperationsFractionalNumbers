#include "Expression.h"
#include "Error.h"

Expression::Expression(const string& inputStr) {
	int firstSpace = inputStr.find(' ');
	int secondSpace = inputStr.rfind(' ');

	string leftOperandStr = inputStr.substr(0, firstSpace);
	string rightOperandStr = inputStr.substr(firstSpace + 1, secondSpace - firstSpace - 1);
	// Парсим операцию
	typeOfOperation = inputStr.substr(secondSpace + 1, (inputStr.length() - firstSpace));

	// Создаем словарь операций
	map<string, ExpressionType> operation_dict;
	operation_dict["+"] = Addition;
	operation_dict["-"] = Substraction;
	operation_dict["*"] = Multiplication;
	operation_dict["/"] = Division;
	operation_dict["^"] = Exponentation;

	// Проверяем , что операция поддерживается
	auto it = operation_dict.find(typeOfOperation);
	if (it == operation_dict.end()) {
		operation = Unknown; 
		return;
	}
	else {
		operation = it->second;
		// При сложении двух десятичных чисел количество знаков после запятой в результате — это максимум из количества знаков после запятой у каждого из слагаемых.
		if (it->second == Substraction || it->second == Addition) pointIndexStrFromEnd = max(leftOperandStr.rfind('.'), rightOperandStr.rfind('.'));
		// При умножении двух десятичных чисел общее количество знаков после запятой в результате равно сумме количества знаков после запятой у обоих множителей.
		else if (it->second == Multiplication) {
			pointIndexStrFromEnd = leftOperandStr.rfind('.') + rightOperandStr.rfind('.');
		}
		// При возведении в степень с целым положительным показателем степени, количество знаков после запятой у числа умножается на значение степени.
		else if (it->second == Exponentation) {
			pointIndexStrFromEnd = leftOperandStr.rfind('.') * stoi(rightOperandStr);
			leftOperand = LongFloatNumber(leftOperandStr);
			exponent = stoi(rightOperandStr);
			return;
		}
		// Добавляем нули к дробной части, чтобы они совпадали по длине
		int lenLeft = leftOperandStr.length();
		int lenRight = rightOperandStr.length();

		int pointOfLeftOp = leftOperandStr.find('.');
		int pointOfRightOp = rightOperandStr.find('.');

		if (lenLeft - pointOfLeftOp < lenRight - pointOfRightOp) {
			int differenceFractionalPartsOperands = (lenRight - pointOfRightOp) - (lenLeft - pointOfLeftOp);
			leftOperandStr.append(differenceFractionalPartsOperands, '0');
		}
		else {
			int differenceFractionalPartsOperands = (lenLeft - pointOfLeftOp) - (lenRight - pointOfRightOp);
			rightOperandStr.append(differenceFractionalPartsOperands, '0');
		}
		leftOperand = LongFloatNumber(leftOperandStr);
		rightOperand = LongFloatNumber(rightOperandStr);
	}
}

string Expression::calculateExpr() {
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
		result = leftOperand ^ exponent;
		break;
	case Unknown:
		Error error(UnsupportedOperator, typeOfOperation);
		error.getErrorMessage(error.errorType, error.errorAttribute);
        return {};
	}

	// Преобразуем результат в строку
    stringstream ss;
	std::reverse(result.operand.begin(), result.operand.end());
    for (auto it : result.operand) {
        ss << it;
    }
    string resultStr = ss.str(); 

	resultStr.erase(resultStr.find_last_not_of('0') + 1); // Удаляем нули в конце строки
	resultStr.erase(0, resultStr.find_first_not_of('0'));
	
	resultStr.insert(pointIndexStrFromEnd, "."); // Вставляем точку в нужную позицию

    return resultStr;
}