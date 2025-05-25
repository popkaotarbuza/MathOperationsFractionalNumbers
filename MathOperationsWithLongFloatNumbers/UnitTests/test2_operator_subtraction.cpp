#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_subtraction
{
	TEST_CLASS(test_operator_subtraction)
	{
	public:

		TEST_METHOD(Sub_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.1");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.1";

			Assert::AreEqual(expected_sub, sub);
		}
		TEST_METHOD(Sub_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.045";

			Assert::AreEqual(expected_sub, sub);
		}
		TEST_METHOD(Sub_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("55.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.0";

			Assert::AreEqual(expected_sub, sub);
		}

		TEST_METHOD(Sub_SimpleLongFloatNumbers)
		{
			LongFloatNumber a("595058404840985955.589589830393");
			LongFloatNumber b("4840985955.58958454940494049089830393");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "595058400000000000.00000528098805950910169607";

			Assert::AreEqual(expected_sub, sub);
		}

		TEST_METHOD(Sub_LongFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("554000000.0");
			LongFloatNumber b("505904.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "553494096.0";

			Assert::AreEqual(expected_sub, sub);
		}
		TEST_METHOD(Sub_LongFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.554000000");
			LongFloatNumber b("0.505904");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.048096";

			Assert::AreEqual(expected_sub, sub);
		}
	};
}