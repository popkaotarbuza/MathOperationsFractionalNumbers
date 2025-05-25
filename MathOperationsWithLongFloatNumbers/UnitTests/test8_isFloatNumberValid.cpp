#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/Expression.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_isFloatNumberValid
{
	TEST_CLASS(test_isFloatNumberValid)
	{
	public:
		
		TEST_METHOD(isFloatNumberValid_SimpleFloatNumber)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("7868948894934.1189008393");

			bool expected_isFlNumValid = true;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		TEST_METHOD(isFloatNumberValid_ZeroIntNumber)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("0");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		TEST_METHOD(isFloatNumberValid_IntNumberPointInStart)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid(".7849480");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		TEST_METHOD(isFloatNumberValid_IntNumberPointInEnd)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("7849480.");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		TEST_METHOD(isFloatNumberValid_RandomChars)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("hdbsjajbvbjnv.3333");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
	};
}
