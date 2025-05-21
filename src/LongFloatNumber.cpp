#include "LongFloatNumber.h"
#include "Expression.h"
#include "Error.h"

LongFloatNumber::LongFloatNumber(const string& inputOperand) {
	int baseLen = 9;  // Длина блока

	string paddedStr = inputOperand;
	int remainder = (paddedStr.length() - paddedStr.find(".") - 1) % baseLen;
	if (remainder != 0) {
		paddedStr.append(baseLen - remainder, '0'); 
	}

	paddedStr.erase(remove(paddedStr.begin(), paddedStr.end(), '.'), paddedStr.end());

	// Разбиваем целую часть на блоки по 9 цифр
	for (int i = paddedStr.size(); i > 0; i -= baseLen) {
		if (i - baseLen < 0) {
			operand.push_back(stoi(paddedStr.substr(0, i)));
		}
		else {
			operand.push_back(stoi(paddedStr.substr(i - baseLen, baseLen)));
		}
	}
}

LongFloatNumber LongFloatNumber::operator+(const LongFloatNumber& addends) const{
	LongFloatNumber result;

	vector<int> vectorLeftOp = this->operand;
	vector<int> vectorRightOp = addends.operand;

	int vectorLenLeft = vectorLeftOp.size();	
	int vectorLenRight = vectorRightOp.size();

	int carry = 0;
	for (int i = 0; i < max(vectorLenLeft, vectorLenRight) || carry; ++i) {
		if (i == vectorLenLeft) {
			vectorLeftOp.push_back(0);
		}

		if (i < vectorLenRight) {
			vectorLeftOp[i] += carry + vectorRightOp[i];
		}
		else {
			vectorLeftOp[i] += carry;
		}

		carry = (vectorLeftOp[i] >= base);
		if (carry) {
			vectorLeftOp[i] -= base; 
		}
	}
	result.operand = vectorLeftOp;

	return result;
}

LongFloatNumber LongFloatNumber::operator-(const LongFloatNumber& subtrahend) const {
	LongFloatNumber result;

	vector<int> vectorLeftOp = this->operand;
	vector<int> vectorRightOp = subtrahend.operand;

	int vectorLenLeft = vectorLeftOp.size();	
	int vectorLenRight = vectorRightOp.size();	

	int carry = 0;
	for (int i = 0; i < vectorLenRight || carry; ++i) {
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

LongFloatNumber LongFloatNumber::operator*(const LongFloatNumber& factors) const {
	LongFloatNumber result;

	vector<int> vectorLeftOp = this->operand;
	vector<int> vectorRightOp = factors.operand;

	int vectorLenLeft = vectorLeftOp.size();		
	int vectorLenRight = vectorRightOp.size();	

	vector<int> vectorResult(vectorLenLeft + vectorLenRight);
	for (int i = 0; i < vectorLenLeft; ++i) {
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
	
	result.operand = vectorResult;
	return result;
}

LongFloatNumber LongFloatNumber::operator/(const LongFloatNumber& divisor) const {
	LongFloatNumber result;

	vector<int> dividend = this->operand;
	vector<int> divider = divisor.operand;

	vector<int> vectorResult;
	LongFloatNumber current;
	for (int i = dividend.size() - 1; i >= 0; --i) {
		// Сдвигаем остаток на один блок и добавляем текущий блок делимого
		current.operand.insert(current.operand.begin(), dividend[i]);

		// подбираем максимальное число x, такое что b * x <= curValue
		int x = 0;
		int leftBorder = 0, rightBorder = base - 1;
		while (leftBorder <= rightBorder)
		{
			int mid = leftBorder + (rightBorder - leftBorder) / 2;
			LongFloatNumber temp = divisor * to_string(mid);
			if (temp <= current)
			{
				x = mid;
				leftBorder = mid + 1;
			}
			else
				rightBorder = mid - 1;
		}
		// Добавляем найденный x в результат
		vectorResult.push_back(x);

		// Обновляем current — вычитаем из него divisor * x
		LongFloatNumber temp = divisor * to_string(x);
		current = current - temp;  // Текущий остаток
	}

	result.operand = vectorResult;
	return result;
}

LongFloatNumber LongFloatNumber::operator^(const int& exponent) const {
	LongFloatNumber result("1");

	LongFloatNumber baseNum = *this;
	int exp = exponent;
	bool negative = false;
	// Проверяем на отрицательный показатель степени
	if (exp < 0) {
		exp = -1*exp;
		negative = true;
	}
	else {
		negative = false;
	}
	while (exp > 0) {
		if (exp % 2 == 1) {
			result = result * baseNum;
		}
		baseNum = baseNum * baseNum;
		exp /= 2;
	}
	// Если показатель степени отрицательный, то единицу делим на результат возведения в степень с положительной экспонентой
	if (negative) {
		result = LongFloatNumber("1") / result;
	}

	for (auto it = result.operand.begin(); it != result.operand.end(); ) {
	if (*it == 0)
		it = result.operand.erase(it);
	else
		++it;
	}

	return result;
}

LongFloatNumber& LongFloatNumber::operator=(const LongFloatNumber& other) {
	if (this != &other) {
		this->operand = other.operand;
	}
	return *this;
}

bool LongFloatNumber::operator<=(const LongFloatNumber& other) const {
	// Сравниваем размеры векторов
	if (this->operand.size() < other.operand.size()) {
		return true;  // Если текущий вектор меньше по размеру, значит, число меньше
	}
	if (this->operand.size() > other.operand.size()) {
		return false;  // Если текущий вектор больше по размеру, значит, число больше
	}

	// Если размеры векторов одинаковые, сравниваем их элементы по порядку
	for (size_t i = 0; i < this->operand.size(); ++i) {
		if (this->operand[i] < other.operand[i]) {
			return true;  // Текущее число меньше
		}
		if (this->operand[i] > other.operand[i]) {
			return false;  // Текущее число больше
		}
	}

	// Если числа одинаковые
	return true;
}

vector<int> LongFloatNumber::getOperand() const {
	return this->operand;
}

