#include "LongFloatNumber.h"
#include "Error.h"

LongFloatNumber::LongFloatNumber(const string& inputStr) {
	size_t firstSpace = inputStr.find(' ');
	size_t secondSpace = inputStr.rfind(' ');

	leftOperand = inputStr.substr(0, firstSpace);
	rightOperand = inputStr.substr(firstSpace + 1, secondSpace - firstSpace - 1);
	typeOfOperation = inputStr.substr(secondSpace + 1, (inputStr.length() - firstSpace));

	lenLeft = leftOperand.length();
	lenRight = rightOperand.length();

	pointOfLeftOp = leftOperand.find('.');
	pointOfRightOp = rightOperand.find('.');

	if (lenLeft - pointOfLeftOp < lenRight - pointOfRightOp) {
		differenceFractionalPartsOperands = (lenRight - pointOfRightOp) - (lenLeft - pointOfLeftOp);
		leftOperand.append(differenceFractionalPartsOperands, '0');
		lenLeft += differenceFractionalPartsOperands;
	}
	else {
		differenceFractionalPartsOperands = (lenLeft - pointOfLeftOp) - (lenRight - pointOfRightOp);
		rightOperand.append(differenceFractionalPartsOperands, '0');
		lenRight += differenceFractionalPartsOperands;
	}
}

vector<int> LongFloatNumber::convertOperandStringToVector(const string& str, const int& lenOp, const int& lenFractPartOp) const {
	vector<int> result;

	// Создаем копию строки, чтобы дополнить нулями, если нужно
	string paddedStr = str;
	int remainder = lenFractPartOp % baseLen;
	if (remainder != 0) {
		paddedStr.append(baseLen - remainder, '0');  // дополняем справа
	}

	// Удаляем точку из строки
	paddedStr.erase(remove(paddedStr.begin(), paddedStr.end(), '.'), paddedStr.end());

	//// Сохраняем позицию точки относительно конца строки
	//pointIndexOut = paddedStr.length() - pointIndex;

	/*for (int i = 0; i < paddedStr.length(); i += baseLen) {
		int remaining = paddedStr.length() - i;
		int currentLen = min(baseLen, remaining);
		result.push_back(stoi(paddedStr.substr(i, currentLen)));
	}*/

	// Обрабатываем строку с конца, беря блоки по 9 символов
	for (int i = paddedStr.size(); i > 0; i -= baseLen) {
		if (i - baseLen < 0) {
			result.push_back(stoi(paddedStr.substr(0, i)));
		}
		else result.push_back(stoi(paddedStr.substr(i - baseLen, baseLen)));
	}
	
	return result;
}

LongFloatNumber LongFloatNumber::operator+(const LongFloatNumber& addends) const{
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = convertOperandStringToVector(leftOperand, lenLeft, lenLeft - pointOfLeftOp - 1);
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = convertOperandStringToVector(rightOperand, lenRight, lenRight - pointOfRightOp - 1);

	size_t vectorLenLeft = vectorLeftOp.size();		// длина строки левого операнда
	size_t vectorLenRight = vectorRightOp.size();	// длина строки левого операнда

	int carry = 0;
	for (size_t i = 0; i < max(vectorLenLeft, vectorLenRight) || carry; ++i) {
		// Если индекс больше или равен текущему размеру массива цифр первого числа, добавляем ноль в конец массива цифр второго числа
		if (i == vectorLenLeft) {
			vectorLeftOp.push_back(0);
		}

		// Добавляем значения в вектор первого числа из обоих векторов и carry
		if (i < vectorLenRight) {
			vectorLeftOp[i] += carry + vectorRightOp[i];
		}
		else {
			vectorLeftOp[i] += carry;
		}

		// Проверяем, нужно ли перенести единицу из одного разряда в другой
		carry = (vectorLeftOp[i] >= base);
		if (carry) {
			vectorLeftOp[i] -= base;  // Если перенос, вычитаем из текущего значения вектора a
		}
	}

	reverse(vectorLeftOp.begin(), vectorLeftOp.end());
	string resultStr = convertResultVectorToString(vectorLeftOp);
	// записываем значение в целую часть результирующего большого числа первое слагаемое, в которое записали сумму целых частей исходных первого и второго операндов
	result.resultNumber = resultStr;

	return result;
}

LongFloatNumber LongFloatNumber::operator-(const LongFloatNumber& subtrahend) const {
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = convertOperandStringToVector(leftOperand, lenLeft, lenLeft - pointOfLeftOp - 1);
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = convertOperandStringToVector(rightOperand, lenRight, lenRight - pointOfRightOp - 1);

	size_t vectorLenLeft = vectorLeftOp.size();		// длина строки левого операнда
	size_t vectorLenRight = vectorRightOp.size();	// длина строки левого операнда

	int carry = 0;
	for (size_t i = 0; i < vectorLenRight || carry; ++i) {
		if (i == vectorLenRight) {
			vectorLeftOp.push_back(0);
		}
		int subtrahend = 0;
		if (i < vectorLenRight) {
			subtrahend = vectorRightOp[i];
		}
		vectorLeftOp[i] -= carry + subtrahend;
		if (vectorLeftOp[i] < 0) {
			carry = 1;
			vectorLeftOp[i] += base;
		}
		else carry = 0;
	}
	reverse(vectorLeftOp.begin(), vectorLeftOp.end());
	string resultStr = convertResultVectorToString(vectorLeftOp);
	result.resultNumber = resultStr;

	return result;
}

LongFloatNumber LongFloatNumber::operator*(const LongFloatNumber& factors) const {
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = convertOperandStringToVector(leftOperand, lenLeft, lenLeft - pointOfLeftOp);
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = convertOperandStringToVector(rightOperand, lenRight, lenRight - pointOfRightOp);

	size_t vectorLenLeft = vectorLeftOp.size();		// длина строки левого операнда
	size_t vectorLenRight = vectorRightOp.size();	// длина строки левого операнда

	vector<int> vectorResult(vectorLenLeft + vectorLenRight);
	for (size_t i = 0; i < vectorLenLeft; ++i) {
		int carry = 0;
		long long current = 0;
		for (int j = 0; j < (int)vectorLenRight || carry; ++j) {
			if (j < (int)vectorLenRight) {
				current = vectorResult[i + j] + vectorLeftOp[i] * 1ll * vectorRightOp[j] + carry;
			}
			else {
				current = vectorResult[i + j] + carry;
			}
			vectorResult[i + j] = int(current % base);
			carry = int(current / base);
		}
	}
	reverse(vectorResult.begin(), vectorResult.end());
	string resultStr = convertResultVectorToString(vectorResult);
	result.resultNumber = resultStr;

	return result;
}

LongFloatNumber LongFloatNumber::operator/(const LongFloatNumber& divisor) const {
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = convertOperandStringToVector(leftOperand, lenLeft, lenLeft - pointOfLeftOp);
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = convertOperandStringToVector(rightOperand, lenRight, lenRight - pointOfRightOp);

	size_t vectorLenLeft = vectorLeftOp.size();		// длина строки левого операнда
	size_t vectorLenRight = vectorRightOp.size();	// длина строки левого операнда

	long long divisorNum = stoi(rightOperand);

	int carry = 0;
	long long current = 0;
	for (int i = (int)vectorLenLeft - 1; i >= 0; --i) {
		current = vectorLeftOp[i] + carry * 1ll * divisorNum;
		vectorLeftOp[i] = int(current % divisorNum);
		carry = int(current / divisorNum);
	}
	return result;
}

LongFloatNumber LongFloatNumber::operator^(const LongFloatNumber& exponent) const {
	LongFloatNumber result;

	int exponentLongFloatNum = stoi(rightOperand);

	LongFloatNumber baseNum = *this;

	while (exponentLongFloatNum > 0) {
		if (exponentLongFloatNum % 2 == 1) {
			result = result * baseNum;
		}
		result = baseNum * baseNum;
		exponentLongFloatNum /= 2;
	}

	return result;
}

LongFloatNumber& LongFloatNumber::operator=(const LongFloatNumber& other) {
	if (this != &other) {
		// Присваиваем все необходимые поля (или используем их копирование)
		this->leftOperand = other.leftOperand;
		this->rightOperand = other.rightOperand;
		this->typeOfOperation = other.typeOfOperation;
		this->resultNumber = other.resultNumber;
		//this->partValue = other.partValue;
	}
	return *this;
}

LongFloatNumber LongFloatNumber::resultExpr(const string& inputStr) {
	LongFloatNumber expr(inputStr);

	if (expr.typeOfOperation == "+") {
		LongFloatNumber result = *this + expr;
		return result;
	}
	else if (expr.typeOfOperation == "-") {
		LongFloatNumber result = *this - expr;
		return result;
	}
	else if (expr.typeOfOperation == "*") {
		LongFloatNumber result = *this * expr;
		return result;
	}
	else if (expr.typeOfOperation == "/") {
		LongFloatNumber result = *this / expr;
		return result;
	}
	else if (expr.typeOfOperation == "^") {
		LongFloatNumber result = *this ^ expr;
		return result;
	}
	else {
		Error error(UnsupportedOperator, typeOfOperation);
		error.getErrorMessage(error.errorType, error.errorAttribute);
	}
}

string LongFloatNumber::convertResultVectorToString(const vector<int>& vec) const {
	int pointIndexStr = max(pointOfLeftOp, pointOfRightOp);

	stringstream ss;

	for (auto it : vec) {
		ss << it;
	}

	string resultStr = ss.str(); ss.str();
	resultStr.insert(pointIndexStr, ".");
	resultStr.erase(resultStr.find_last_not_of('0') + 1);

	return resultStr;
}
