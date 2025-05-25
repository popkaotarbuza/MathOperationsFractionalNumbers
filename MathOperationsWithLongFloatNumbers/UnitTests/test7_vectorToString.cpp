#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_vectorToString
{
	TEST_CLASS(test_vectorToString)
	{
	public:
		
		TEST_METHOD(VecToStr_SimpleLongFloatNumber)
		{
			LongFloatNumber result;

			vector<int> IntPart = { 9, 3, 0, 3, 9, 0, 3, 4, 9, 8, 4, 0, 9, 4,0,0,0 };
			vector<int> FractPart = { 9,3,9,8,9,3,2,9,3,8,3,0,3 };

			result.setIntPart(IntPart);
			result.setFractPart(FractPart);

			string resultStr = result.vectorToString(result);

			string expected_resultStr = "93039034984094000.9398932938303";

			Assert::AreEqual(expected_resultStr, resultStr);
		}
		TEST_METHOD(VecToStr_ZeroNumber)
		{
			LongFloatNumber result;

			vector<int> IntPart = { 0 };
			vector<int> FractPart = { 0 };

			result.setIntPart(IntPart);
			result.setFractPart(FractPart);

			string resultStr = result.vectorToString(result);

			string expected_resultStr = "0.0";

			Assert::AreEqual(expected_resultStr, resultStr);
		}
		TEST_METHOD(VecToStr_LongFloatNumber_WithZeroFractPart)
		{
			LongFloatNumber result;

			vector<int> IntPart = { 9, 3, 0, 3, 9, 0, 3, 4, 9, 8, 4, 0, 9, 4 };
			vector<int> FractPart = { 0 };

			result.setIntPart(IntPart);
			result.setFractPart(FractPart);

			string resultStr = result.vectorToString(result);

			string expected_resultStr = "93039034984094.0";

			Assert::AreEqual(expected_resultStr, resultStr);
		}

		TEST_METHOD(VecToStr_LongFloatNumber_WithZeroIntPart)
		{
			LongFloatNumber result;

			vector<int> IntPart = { 0 };
			vector<int> FractPart = { 0,0,0,9,3,9,8,9,3,2,9,3,8,3,0,3 };

			result.setIntPart(IntPart);
			result.setFractPart(FractPart);

			string resultStr = result.vectorToString(result);

			string expected_resultStr = "0.0009398932938303";

			Assert::AreEqual(expected_resultStr, resultStr);
		}
	};
}
