#include "LongFloatNumber.h"

LongFloatNumber::LongFloatNumber(LongFloatNumberPart part)
	: part(part){};

void LongFloatNumber::parseInputString(const string& inputStr) {
	vector<int> longNumber();
	const int base = 1000 * 1000 * 1000;

	string firstOperand = getSubstr(inputStr, 0, inputStr.find(' ', 0));
	string secondOperand = getSubstr(inputStr, inputStr.find(' ', 0), inputStr.rfind(' ', 0));

	LongFloatNumberPart partNumber;
	switch (partNumber) {
		case (IntegerPart) {

		}
		case (FractionalPart) {

		}
	}
}

string LongFloatNumber::getSubstr(const string& str, const int start, const int end) {
	string resultStr;

	int i = start;
	while (i < end) {
		resultStr += str[i];
		i++;
	}

	return resultStr;
}

LongFloatNumber LongFloatNumber::operator+(const LongFloatNumber& addends) const{
	LongFloatNumber result;

	int carry = 0;
	/*for (int i = 0; i < max(first_addens.size(), addends.size()) || carry; ++i) {
		if (i == first_addens.size())
			first_addens.push_back(0);
		first_addens[i] += carry + (i < addends.size() ? addends[i] : 0);
		carry = first_addens[i] >= base;
		if (carry)  first_addens[i] -= base;
	}*/
	return result;
}

LongFloatNumber LongFloatNumber::operator-(const LongFloatNumber& subtrahend) const {
	LongFloatNumber result;
	return result;
}

LongFloatNumber LongFloatNumber::operator*(const LongFloatNumber& factors) const {
	LongFloatNumber result;
	return result;
}

LongFloatNumber LongFloatNumber::operator/(const LongFloatNumber& divisor) const {
	LongFloatNumber result;
	return result;
}

LongFloatNumber LongFloatNumber::operator^(const LongFloatNumber& exponent) const {
	LongFloatNumber result;
	return result;
}

string LongFloatNumber::pullExpr(const string& inputStr) {
	string typeOfOperation = getSubstr(inputStr, inputStr.rfind(' ', 0), inputStr.length());
	LongFloatNumber number1;
	LongFloatNumber number2;
	if (typeOfOperation == "+") {

	}
	else if (typeOfOperation == "-") {
	}
	else if (typeOfOperation == "*") {
	}
	else if (typeOfOperation == "/") {
	}
	else if (typeOfOperation == "^") {
	}

}