#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_multiplication
{
	TEST_CLASS(test_operator_multiplication)
	{
	public:

		TEST_METHOD(Mult_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.1");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "25.5";

			Assert::AreEqual(expected_sum, sum);
		}
		TEST_METHOD(Mult_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "0.00025";

			Assert::AreEqual(expected_sum, sum);
		}
		TEST_METHOD(Mult_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("56.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "3080.0";

			Assert::AreEqual(expected_sum, sum);
		}

		TEST_METHOD(Mult_LongFloatNumbers)
		{
			LongFloatNumber a("99999.999");
			LongFloatNumber b("88888.888");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "8888888711.111112";

			Assert::AreEqual(expected_mult, mult);
		}

		TEST_METHOD(Mult_ZeroFractPartAndZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "2.75";

			Assert::AreEqual(expected_mult, mult);
		}

		TEST_METHOD(Mult_VerySmallNumbers)
		{
			LongFloatNumber a("0.0001");
			LongFloatNumber b("0.0001");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "0.00000001";

			Assert::AreEqual(expected_mult, mult);
		}

	};
}
