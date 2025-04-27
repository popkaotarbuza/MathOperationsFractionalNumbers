#include "Expression.h"
#include "Error.h"

Expression::Expression(const string& inputStr) 
	: errorType(NoError), typeOper(Unknown) {

	// Парсим первый операнд
	int firstSpace = inputStr.find(' ');
	string leftOperandStr = inputStr.substr(0, firstSpace);
	int lenLeft = leftOperandStr.length();

	// Проверяем , что первый операнд корректен
	if (leftOperandStr.empty()) {
		errorType = OnlyTwoOperands;
		errorAttribute = leftOperandStr;
		return;
	}
	else if (lenLeft - 1 > 200) {
		errorType = OperandOutOfRange;
		errorAttribute = leftOperandStr;
		return;
	}
	for (auto it : leftOperandStr) {
		if (!isdigit(it) && it != '.') {
			errorType = InvalidOperand;
			errorAttribute = leftOperandStr;
			return;
		}
	}

	// Парсим второй операнд
	int secondSpace = inputStr.rfind(' ');
	string rightOperandStr = inputStr.substr(firstSpace + 1, secondSpace - firstSpace - 1);
	int lenRight = rightOperandStr.length();

	// Проверяем , что второй операнд корректен
	if (rightOperandStr.empty()) {
		errorType = OnlyTwoOperands;
		errorAttribute = rightOperandStr;
		return;
	}
	else if (lenRight - 1 > 200) {
		errorType = OperandOutOfRange;
		errorAttribute = rightOperandStr;
		return;
	}
	for (auto it : rightOperandStr) {
		if (!isdigit(it) && it != '.') {
			errorType = InvalidOperand;
			errorAttribute = rightOperandStr;
			return;
		}
	}

	// Создаем словарь операций
	map<string, ExpressionType> operation_dict{
		{"+", Addition},
		{"-", Substraction},
		{"*", Multiplication},
		{"/", Division},
		{"^", Exponentation}
	};

	// Парсим операцию
	valOper = inputStr.substr(secondSpace + 1, (inputStr.length() - firstSpace));

	// Проверяем , что операция поддерживается
	auto it = operation_dict.find(valOper);
	if (it == operation_dict.end()) {
		errorType = UnsupportedOperator;
		errorAttribute = valOper;
		return;
	}

	typeOper = it->second;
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

string Expression::calculateExpr() {
	LongFloatNumber result;

	switch(typeOper) {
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
	}

	vector<int> resultVector = result.getOperand();

	// Преобразуем результат в строку
    stringstream ss;
	std::reverse(resultVector.begin(), resultVector.end());
    for (auto it : resultVector) {
        ss << it;
    }
    string resultStr = ss.str(); 

	resultStr.erase(resultStr.find_last_not_of('0') + 1); // Удаляем нули в конце строки
	resultStr.erase(0, resultStr.find_first_not_of('0'));
	
	resultStr.insert(pointIndexStrFromEnd, "."); // Вставляем точку в нужную позицию

    return resultStr;
}

ErrorType Expression::getErrorType() const {
	return this->errorType;
}
string Expression::getErrorAttribute() const {
	return this->errorAttribute;
}