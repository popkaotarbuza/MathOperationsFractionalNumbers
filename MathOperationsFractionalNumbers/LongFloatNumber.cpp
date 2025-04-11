#include "LongFloatNumber.h"
#include "Expression.h"
#include "Error.h"

LongFloatNumber::LongFloatNumber(const string& str) {
	int baseLen = 9; // соответственно цифр будет в блоке

	// Создаем копию строки, чтобы дополнить нулями, если нужно
	string paddedStr = str;
	int remainder = str.find('.') % baseLen;
	if (remainder != 0) {
		paddedStr.append(baseLen - remainder, '0');  // дополняем справа
	}

	// Удаляем точку из строки
	paddedStr.erase(remove(paddedStr.begin(), paddedStr.end(), '.'), paddedStr.end());

	// Обрабатываем строку с конца, беря блоки по 9 символов
	for (int i = paddedStr.size(); i > 0; i -= baseLen) {
		if (i - baseLen < 0) {
			operand.push_back(stoi(paddedStr.substr(0, i)));
		}
		else operand.push_back(stoi(paddedStr.substr(i - baseLen, baseLen)));
	}
}

LongFloatNumber& LongFloatNumber::operator+(const LongFloatNumber& addends) const{
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = this->operand;
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = addends.operand;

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

	// записываем значение в целую часть результирующего большого числа первое слагаемое, в которое записали сумму целых частей исходных первого и второго операндов
	result.operand = vectorLeftOp;

	return result;
}

LongFloatNumber& LongFloatNumber::operator-(const LongFloatNumber& subtrahend) const {
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = this->operand;
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = subtrahend.operand;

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
	result.operand = vectorLeftOp;

	return result;
}

LongFloatNumber& LongFloatNumber::operator*(const LongFloatNumber& factors) const {
	LongFloatNumber result;

	// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorLeftOp = this->operand;
	// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	vector<int> vectorRightOp = factors.operand;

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

	return result;
}

LongFloatNumber& LongFloatNumber::operator/(const LongFloatNumber& divisor) const {
	LongFloatNumber result;

	//// контейнер для хранения первого операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	//vector<int> vectorLeftOp = this->operand;
	//// контейнер для хранения второго операнда выражения, где его элементы - части большого числа (большего чем int и long long), каждое из которых меньше base
	//vector<int> vectorRightOp = divisor.operand;

	//size_t vectorLenLeft = vectorLeftOp.size();		// длина строки левого операнда
	//size_t vectorLenRight = vectorRightOp.size();	// длина строки левого операнда

	//int divisorNum = accumulate(vectorRightOp;

	//int carry = 0;
	//long long current = 0;
	//for (int i = (int)vectorLenLeft - 1; i >= 0; --i) {
	//	current = vectorLeftOp[i] + carry * 1ll * divisorNum;
	//	vectorLeftOp[i] = int(current % divisorNum);
	//	carry = int(current / divisorNum);
	//}
	return result;
}

LongFloatNumber& LongFloatNumber::operator^(const LongFloatNumber& exponent) const {
	LongFloatNumber result;

	/*LongFloatNumber baseNum = *this;

	int exponentLongFloatNum = exponent;

	while (exponentLongFloatNum > 0) {
		if (exponentLongFloatNum % 2 == 1) {
			result = result * baseNum;
		}
		result = baseNum * baseNum;
		exponentLongFloatNum /= 2;
	}*/

	return result;
}

string& LongFloatNumber::toString() const {
	Expression expr;
	stringstream ss;

	for (auto it : operand) {
		ss << it;
	}

	string resultStr = ss.str();
	resultStr.insert(expr.pointIndexStr, ".");
	resultStr.erase(resultStr.find_last_not_of('0') + 1);

	return resultStr;
}

LongFloatNumber& LongFloatNumber::operator=(const LongFloatNumber& other) {
	if (this != &other) {
		this->operand = other.operand;
	}
	return *this;
}
