#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_division
{
	TEST_CLASS(test_operator_division)
	{
	public:

		TEST_METHOD(Div_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.0");
			a.setPrecision(20);
			LongFloatNumber b("5.0");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "1.0";

			Assert::AreEqual(expected_div, div);
		}
		TEST_METHOD(Div_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			a.setPrecision(10);
			LongFloatNumber b("0.005");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "10.0";

			Assert::AreEqual(expected_div, div);
		}
		TEST_METHOD(Div_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("55.0");
			a.setPrecision(10);
			LongFloatNumber b("55.0");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "1.0";

			Assert::AreEqual(expected_div, div);
		}

		TEST_METHOD(Div_SimpleLongFloatNumbers)
		{
			LongFloatNumber a("554000000.4905");
			a.setPrecision(10);
			LongFloatNumber b("505904.04952");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "1095.0693140648";

			Assert::AreEqual(expected_div, div);
		}

		TEST_METHOD(Div_SimpleLongFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("554000000.0");
			a.setPrecision(10);
			LongFloatNumber b("505904.0");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "1095.0694202852";

			Assert::AreEqual(expected_div, div);
		}
		TEST_METHOD(Div_SimpleLongFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.005499493");
			a.setPrecision(10);
			LongFloatNumber b("0.058494843983");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "0.0940167137";

			Assert::AreEqual(expected_div, div);
		}
		TEST_METHOD(Div_SimpleFloatNumber_NumberOne)
		{
			LongFloatNumber a("1.0");
			a.setPrecision(10);
			LongFloatNumber b("74847.83");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "0.0000133604";

			Assert::AreEqual(expected_div, div);
		}
		TEST_METHOD(Div_SimpleLongFloatNumber_NumberOne)
		{
			LongFloatNumber a("1.0");
			a.setPrecision(30);
			LongFloatNumber b("26918537243305.39493");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "0.000000000000037149121104219683";

			Assert::AreEqual(expected_div, div);
		}

		TEST_METHOD(Div_SimpleLongLongFloatNumbers)
		{
			LongFloatNumber a("748473937393783403484048943783938.9389374947494");
			a.setPrecision(30);
			LongFloatNumber b("83979474943783493783.843947494749437937394740483");
			LongFloatNumber c = a / b;
			string div = c.getResult();

			string expected_div = "8912581769471.857402413657922929007638010088"; 

			Assert::AreEqual(expected_div, div);
		}
		
	};
}
