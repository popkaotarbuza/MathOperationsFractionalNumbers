#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_exponentation
{
	TEST_CLASS(test_operator_exponentation)
	{
	public:

		TEST_METHOD(Exp_FloatNumber_ToPower)
		{
			LongFloatNumber a("5.5");
			LongFloatNumber b("3");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "166.375";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_FloatNumber_ZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("2");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "0.0025";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_FloatNumber_ZeroFractPart)
		{
			LongFloatNumber a("5.0000000");
			LongFloatNumber b("4");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "625.0";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_LongFloatNumber)
		{
			LongFloatNumber a("57484793.393");
			LongFloatNumber b("2");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "3304501471435896.452449";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_AnyNumber_ToZero)
		{
			LongFloatNumber a("99.99");
			LongFloatNumber b("0");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "1.0";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_Two_ToPower_100)
		{
			LongFloatNumber a("2.0");
			LongFloatNumber b("100");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "1267650600228229401496703205376.0";

			Assert::AreEqual(expected_exp, exp);
		}

		TEST_METHOD(Exp_LongDecimal_ToPower)
		{
			LongFloatNumber a("2743898493983.833");
			LongFloatNumber b("3");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "20658753989208292000698033742583762879.898670537";

			Assert::AreEqual(expected_exp, exp);
		}


	};
}
