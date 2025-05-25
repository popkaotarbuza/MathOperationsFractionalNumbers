#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_addition
{
	TEST_CLASS(test_operator_addition)
	{
	public:
		
		TEST_METHOD(Add_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.0");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "10.0";

			Assert::AreEqual(expected_add, add);
		}
		TEST_METHOD(Add_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "0.055";

			Assert::AreEqual(expected_add, add);
		}
		TEST_METHOD(Add_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("55.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "110.0";

			Assert::AreEqual(expected_add, add);
		}
		TEST_METHOD(Add_LongFloatNumbers)
		{
			LongFloatNumber a("9999999.99999");
			LongFloatNumber b("1.00001");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "10000001.0";

			Assert::AreEqual(expected_add, add);
		}

		TEST_METHOD(Add_LongFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("99999.0");
			LongFloatNumber b("1000001.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "1100000.0";

			Assert::AreEqual(expected_add, add);
		}

		TEST_METHOD(Add_LongFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.99999");
			LongFloatNumber b("0.000001");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "0.999991";

			Assert::AreEqual(expected_add, add);
		}

	};
}
