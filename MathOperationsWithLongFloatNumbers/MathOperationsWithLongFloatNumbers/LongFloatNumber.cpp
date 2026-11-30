/**
 * \file LongFloatNumber.cpp
 * \brief Реализация класса LongFloatNumber: длинная арифметика с точностью.
 */

#include "LongFloatNumber.h"
#include "Expression.h"
#include "Error.h"


LongFloatNumber::LongFloatNumber(const string& inputOperand)
	: resultStr(inputOperand)
{
	// Поиск позиции точки
	int pointPos = inputOperand.find('.');

	// Обработка целой части (до точки или всю строку, если точки нет)
	fillDigits(IntPart, inputOperand, 0, pointPos == string::npos ? inputOperand.size() : pointPos);

	// Обработка дробной части (если есть)
	if (pointPos != string::npos) {
		fillDigits(FractPart, inputOperand, pointPos + 1, inputOperand.size());
		if (FractPart.empty()) FractPart.push_back(0); // если дробная часть отсутствует после точки
	}
	else {
		FractPart.push_back(0); // если точки не было, дробная часть — [0]
	}
}

void LongFloatNumber::fillDigits(vector<int>& vec, const string& str, int from, int to) {
	// Проходим по символам строки str от позиции from до позиции to (не включая to)
	for (int i = from; i < to; ++i) {
		char ch = str[i]; // Берём текущий символ
		// Если символ является цифрой ('0'..'9')
		if (ch >= '0' && ch <= '9') {
			vec.push_back(ch - '0'); // Преобразуем символ в число и добавляем в вектор
		}
	}
}
/// Оператор сложения двух LongFloatNumber.
/// Складывает два числа поразрядно: сначала дробные части, затем целые.
/// Учитывает перенос (carry) между частями.
/// Результат возвращается как новый LongFloatNumber.
LongFloatNumber LongFloatNumber::operator+(const LongFloatNumber& addends) const {
	LongFloatNumber result;

	// Копируем целые и дробные части обоих операндов во временные вектора
	vector<int> IntPartLeftOp = this->IntPart;
	vector<int> FractPartLeftOp = this->FractPart;
	vector<int> IntPartRightOp = addends.IntPart;
	vector<int> FractPartRightOp = addends.FractPart;

	// --- Сложение дробной части ---
	// Выравниваем длины дробных частей, дополняя нулями справа
	size_t maxFractLen = std::max(FractPartLeftOp.size(), FractPartRightOp.size());
	while (FractPartLeftOp.size() < maxFractLen) FractPartLeftOp.push_back(0);
	while (FractPartRightOp.size() < maxFractLen) FractPartRightOp.push_back(0);

	result.FractPart.resize(maxFractLen);

	int carry = 0; // Перенос к следующему разряду
	// Складываем дробные части справа налево
	for (int i = static_cast<int>(maxFractLen) - 1; i >= 0; --i) {
		int sum = FractPartLeftOp[i] + FractPartRightOp[i] + carry;
		result.FractPart[i] = sum % 10;
		carry = sum / 10;
	}

	// --- Сложение целой части ---
	// Выравниваем длины целых частей, дополняя нулями слева
	size_t maxIntLen = max(IntPartLeftOp.size(), IntPartRightOp.size());
	while (IntPartLeftOp.size() < maxIntLen) IntPartLeftOp.insert(IntPartLeftOp.begin(), 0);
	while (IntPartRightOp.size() < maxIntLen) IntPartRightOp.insert(IntPartRightOp.begin(), 0);

	result.IntPart.resize(maxIntLen);

	// Складываем целые части справа налево, учитывая перенос из дробной части
	for (int i = static_cast<int>(maxIntLen) - 1; i >= 0; --i) {
		int sum = IntPartLeftOp[i] + IntPartRightOp[i] + carry;
		result.IntPart[i] = sum % 10;
		carry = sum / 10;
	}

	// Если после сложения остался перенос — добавляем его в начало
	if (carry > 0) {
		result.IntPart.insert(result.IntPart.begin(), carry);
	}

	// Формируем строковое представление результата
	result.resultStr = vectorToString(result);

	return result;
}


/// Оператор вычитания для LongFloatNumber.
/// Выполняет вычитание (по модулю) поразрядно: сначала дробные части, затем целые.
/// Обрабатывает заимствование (borrow) между разрядами.
LongFloatNumber LongFloatNumber::operator-(const LongFloatNumber& subtrahend) const {
	LongFloatNumber result;

	// Копируем целые и дробные части обоих операндов во временные вектора
	vector<int> IntPartLeftOp = this->IntPart;
	vector<int> FractPartLeftOp = this->FractPart;
	vector<int> IntPartRightOp = subtrahend.IntPart;
	vector<int> FractPartRightOp = subtrahend.FractPart;

	// --- Вычитание дробной части ---
	// Выравниваем длину дробных частей, дополняя нулями справа
	size_t maxFractLen = max(FractPartLeftOp.size(), FractPartRightOp.size());
	while (FractPartLeftOp.size() < maxFractLen) FractPartLeftOp.push_back(0);
	while (FractPartRightOp.size() < maxFractLen) FractPartRightOp.push_back(0);

	result.FractPart.resize(maxFractLen);

	int borrow = 0; // Заимствование из следующего разряда
	// Вычитаем дробные части справа налево
	for (int i = static_cast<int>(maxFractLen) - 1; i >= 0; --i) {
		int diff = FractPartLeftOp[i] - FractPartRightOp[i] - borrow;
		if (diff < 0) {
			diff += 10;     // Заимствуем 1 у более старшего разряда
			borrow = 1;
		}
		else {
			borrow = 0;
		}
		result.FractPart[i] = diff;
	}

	// --- Вычитание целой части ---
	// Выравниваем длину целых частей, дополняя нулями слева
	size_t maxIntLen = max(IntPartLeftOp.size(), IntPartRightOp.size());
	while (IntPartLeftOp.size() < maxIntLen) IntPartLeftOp.insert(IntPartLeftOp.begin(), 0);
	while (IntPartRightOp.size() < maxIntLen) IntPartRightOp.insert(IntPartRightOp.begin(), 0);

	result.IntPart.resize(maxIntLen);

	// Вычитаем целые части справа налево, учитывая заимствование из дробной части
	for (int i = static_cast<int>(maxIntLen) - 1; i >= 0; --i) {
		int diff = IntPartLeftOp[i] - IntPartRightOp[i] - borrow;
		if (diff < 0) {
			diff += 10;     // Заимствуем у следующего разряда
			borrow = 1;
		}
		else {
			borrow = 0;
		}
		result.IntPart[i] = diff;
	}

	// Формируем строковое представление результата
	result.resultStr = vectorToString(result);

	return result;
}


/// Оператор умножения для LongFloatNumber.
/// Переводит оба числа во вектор цифр без точки (целое и дробное вместе), умножает их "в столбик" (поразрядно, как на бумаге), а затем правильно отделяет целую и дробную части в результате.
LongFloatNumber LongFloatNumber::operator*(const LongFloatNumber& factor) const {
	LongFloatNumber result;

	// Копируем целые и дробные части обоих операндов
	vector<int> IntPartLeftOp = this->IntPart;
	vector<int> FractPartLeftOp = this->FractPart;
	vector<int> IntPartRightOp = factor.IntPart;
	vector<int> FractPartRightOp = factor.FractPart;

	// Собираем сплошные числа (без точки) для обоих операндов
	vector<int> leftOp = IntPartLeftOp;
	leftOp.insert(leftOp.end(), FractPartLeftOp.begin(), FractPartLeftOp.end());
	vector<int> rightOp = IntPartRightOp;
	rightOp.insert(rightOp.end(), FractPartRightOp.begin(), FractPartRightOp.end());

	int lenLeftOp = leftOp.size();
	int lenRightOp = rightOp.size();

	// Вектор для результата умножения, максимальная длина — сумма длин множителей
	vector<int> product(lenLeftOp + lenRightOp, 0);

	// Умножаем поразрядно, как на бумаге (столбиком), начиная с младших разрядов
	for (int i = lenLeftOp - 1; i >= 0; --i) {
		int carry = 0;
		for (int j = lenRightOp - 1; j >= 0; --j) {
			int temp = product[i + j + 1] + leftOp[i] * rightOp[j] + carry;
			product[i + j + 1] = temp % 10;
			carry = temp / 10;
		}
		product[i] += carry;
	}

	// Убираем незначащие нули слева
	while (product.size() > 1 && product[0] == 0) {
		product.erase(product.begin());
	}

	// Количество знаков после запятой в результате — сумма длин дробных частей обоих множителей
	size_t fractLen = FractPartLeftOp.size() + FractPartRightOp.size();

	// Разделяем product на целую и дробную части:
	if (fractLen >= product.size()) {
		// Если вся строка product — дробная часть, целая часть — 0
		result.IntPart = { 0 };
		result.FractPart.resize(fractLen);
		// Копируем все полученные цифры в конец дробной части, оставляя ведущие нули
		int offset = fractLen - product.size();
		for (size_t i = 0; i < product.size(); ++i) {
			result.FractPart[offset + i] = product[i];
		}
	}
	else {
		// Если есть целая часть, отделяем нужное количество разрядов
		size_t intLen = product.size() - fractLen;
		result.IntPart.assign(product.begin(), product.begin() + intLen);
		result.FractPart.assign(product.begin() + intLen, product.end());
	}

	// Формируем строковое представление результата
	result.resultStr = vectorToString(result);

	return result;
}

/// Оператор деления для LongFloatNumber.
/// Делит два числа с плавающей точкой поразрядно, реализуя "деление в столбик" с заданной точностью.
/// Масштабирует делимое для получения нужного количества знаков после запятой.
LongFloatNumber LongFloatNumber::operator/(const LongFloatNumber& divisor) const {
	LongFloatNumber result;

	// Копируем целые и дробные части обоих операндов
	vector<int> IntPartLeftOp = this->IntPart;
	vector<int> FractPartLeftOp = this->FractPart;
	vector<int> IntPartRightOp = divisor.IntPart;
	vector<int> FractPartRightOp = divisor.FractPart;

	int digitsAfterDot = this->precision; // Кол-во знаков после запятой частного

	// Собираем оба числа как массивы цифр (без точки)
	vector<int> leftOp = IntPartLeftOp;
	leftOp.insert(leftOp.end(), FractPartLeftOp.begin(), FractPartLeftOp.end());
	vector<int> rightOp = IntPartRightOp;
	rightOp.insert(rightOp.end(), FractPartRightOp.begin(), FractPartRightOp.end());

	// --- Масштабируем делитель ---
	int scaleDivisor = (int)FractPartLeftOp.size() - (int)FractPartRightOp.size();
	if (scaleDivisor > 0) {
		rightOp.insert(rightOp.end(), scaleDivisor - 1, 0); // Добавляем нули к делителю

	}
	// --- Масштабируем делимое ---
	// Добавляем справа столько нулей, чтобы компенсировать разницу дробных частей и обеспечить нужную точность
	int scale = digitsAfterDot + (int)FractPartRightOp.size() - (int)FractPartLeftOp.size();
	if (scale > 0) {
		leftOp.insert(leftOp.end(), scale, 0);
		
	}

	// Удаляем ведущие нули в обоих операндах (если есть)
	removeLeadingZeros(leftOp);
	removeLeadingZeros(rightOp);

	vector<int> quotient;  // Цифры результата (ответа)
	vector<int> remainder; // Остаток на каждом шаге деления

	LongFloatNumber rOp; // Для представления делителя (rightOp)
	rOp.FractPart = { 0 };
	LongFloatNumber lOp; // Для разности (остатка)
	lOp.FractPart = { 0 };

	// --- Деление в столбик ---
	for (int digit : leftOp) {
		// Добавляем очередную цифру к остатку
		remainder.push_back(digit);
		removeLeadingZeros(remainder);

		// Подбираем максимально возможную цифру частного на текущем разряде
		int lo = 0, hi = 9, x = 0;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;

			rOp.IntPart = rightOp;
			LongFloatNumber productRes = rOp * LongFloatNumber(to_string(mid));
			vector<int> product = productRes.IntPart;

			// Сравниваем остаток с текущим произведением: remainder >= rightOp * mid
		
			if (isGreaterOrEqual(remainder, product)) {
				x = mid;
				lo = mid + 1;
			}
			else {
				hi = mid - 1;
			}
		}

		// Добавляем найденную цифру к результату
		quotient.push_back(x);

		// Вычитаем из остатка произведение делителя на найденную цифру
		rOp.IntPart = rightOp;
		LongFloatNumber subtractValRes = rOp * LongFloatNumber(to_string(x));
		vector<int> subtractVal = subtractValRes.IntPart;

		rOp.IntPart = remainder;
		lOp.IntPart = subtractVal;
		LongFloatNumber subtractVectors = rOp - lOp;

		remainder = subtractVectors.IntPart;
	}

	// --- Формируем целую и дробную части результата ---
	int totalDigitsInQuotient = (int)quotient.size();
	int intLen = totalDigitsInQuotient - digitsAfterDot; // Кол-во цифр в целой части результата
	if (intLen < 1) intLen = 1;  // минимум одна цифра в целой части

	if ((size_t)intLen > quotient.size()) {
		intLen = (int)quotient.size();
	}

	if (intLen == 0) {
		// Вся последовательность — дробная часть, целая часть 0
		result.IntPart = { 0 };
		result.FractPart.assign(quotient.begin(), quotient.end());
	}
	else if ((size_t)intLen >= quotient.size()) {
		// Вся последовательность — целая часть, дробной нет
		result.IntPart.assign(quotient.begin(), quotient.end());
		result.FractPart.clear();
	}
	else {
		// Обычный случай — разделяем на целую и дробную части
		result.IntPart.assign(quotient.begin(), quotient.begin() + intLen);
		result.FractPart.assign(quotient.begin() + intLen, quotient.end());
	}

	// Сохраняем строковое представление результата
	result.resultStr = vectorToString(result);

	return result;
}

/// Последовательно удаляет первые элементы вектора, пока они равны нулю, но оставляет хотя бы одну цифру.
/// Используется для корректного представления числа без лишних ведущих нулей.
void LongFloatNumber::removeLeadingZeros(vector<int>& num) const {
	while (num.size() > 1 && num[0] == 0)
		num.erase(num.begin());
}

/// Определяет, больше или равно первое число(firstNum) второму(secondNum).
/// Сравнение производится поразрядно, начиная со старших разрядов.
bool LongFloatNumber::isGreaterOrEqual(const vector<int>& firstNum, const vector<int>& secondNum) const {
	if (firstNum.size() != secondNum.size()) return firstNum.size() > secondNum.size();
	for (size_t i = 0; i < firstNum.size(); ++i) {
		if (firstNum[i] != secondNum[i]) return firstNum[i] > secondNum[i];
	}
	return true; // равно
}


/// Оператор возведения в целую степень для LongFloatNumber.
/// Использует быстрый (биномиальный) алгоритм возведения в степень ("быстрое возведение в степень").
/// Обрабатывает только целые показатели степени (из строки в int).
LongFloatNumber LongFloatNumber::operator^(const LongFloatNumber& exponent) const {
	LongFloatNumber result("1.0"); // Начинаем с единицы

	LongFloatNumber baseNum = *this;
	int exp = stoi(exponent.resultStr); // Преобразуем показатель степени в int

	// Быстрое возведение в степень: перемножаем только нужные степени двойки (разложение по битам)
	while (exp > 0) {
		// Если текущий бит показателя равен 1 — умножаем результат на текущее основание
		if (exp % 2 == 1) {
			result = result * baseNum;
		}
		// Возводим основание в квадрат для следующего разряда показателя
		baseNum = baseNum * baseNum;
		exp /= 2;
	}

	result.resultStr = vectorToString(result); // Собираем строковое представление результата

	return result;
}


LongFloatNumber& LongFloatNumber::operator=(const LongFloatNumber& other) {
	if (this != &other) {
		this->resultStr = other.resultStr;
		this->IntPart = other.IntPart;
		this->FractPart = other.FractPart;
		this->precision = other.precision;
	}
	return *this;
}

string LongFloatNumber::getResult() const {
	return this->resultStr;
}

void LongFloatNumber::setPrecision(const int& precision) {
	this->precision = precision;
}


/// Преобразует раздельные векторы целой и дробной частей LongFloatNumber в строковое представление.
/// Обрезает незначащие нули: ведущие нули в целой части и хвостовые (trailing) нули в дробной.
/// Если дробная часть полностью отсутствует — после точки записывается '0'.
string LongFloatNumber::vectorToString(const LongFloatNumber& input) const {
	string result;

	vector<int> intPartCopy  = input.IntPart;
	vector<int> fractPartCopy  = input.FractPart;

	// Удаляем незначащие нули с конца дробной части
	while (!fractPartCopy.empty() && fractPartCopy .back() == 0) {
		fractPartCopy .pop_back();
	}

	// Удаляем ведущие нули из целой части (оставляем хотя бы одну цифру)
	while (intPartCopy .size() > 1 && intPartCopy [0] == 0) {
		intPartCopy .erase(intPartCopy .begin());
	}

	// Добавляем целую часть в результат
	for (int d : intPartCopy ) {
		result += '0' + d;
	}

	result += '.'; // Добавляем разделитель дробной части

	// Добавляем дробную часть (если есть хотя бы одна цифра)
	if (!fractPartCopy .empty()) {
		for (int d : fractPartCopy ) {
			result += '0' + d;
		}
	}
	else {
		result += '0'; // Если дробная часть пуста, добавляем '0' после точки
	}

	return result;
}
