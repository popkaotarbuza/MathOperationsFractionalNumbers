#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/Expression.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_compareOperands
{
	TEST_CLASS(test_compareOperands)
	{
	public:
		
		TEST_METHOD(cmp_CompareZeros)
		{
			Expression expr("0.0 0.0 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 0;

			Assert::AreEqual(expected_cmp, cmp);
		}
		TEST_METHOD(cmp_CompareSimpleFloatNumbers_FirstBiggerThanSecond)
		{
			Expression expr("2349.949 84.90393 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		TEST_METHOD(cmp_CompareSimpleFloatNumbers_SecondBiggerThanFirst)
		{
			Expression expr("84.90393 2349.949 +");
			int cmp = expr.compareOperands();

			int expected_cmp = -1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		TEST_METHOD(cmp_CompareSimpleLongSmallFloatNumbers_FirstBiggerThanSecond)
		{
			Expression expr("0.00000002 0.00000000000004 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		TEST_METHOD(cmp_CompareSimpleLongSmallFloatNumbers_Equal)
		{
			Expression expr("0.00000000000004322 0.00000000000004322 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 0;

			Assert::AreEqual(expected_cmp, cmp);
		}
	};
}
