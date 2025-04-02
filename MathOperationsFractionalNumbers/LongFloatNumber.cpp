#include "LongFloatNumber.h"

LongFloatNumber::LongFloatNumber() {};



LongFloatNumber LongFloatNumber::operator+(const LongFloatNumber& addends) const{
	LongFloatNumber result;
	const int base = 1000 * 1000 * 1000;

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