#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_constructor_LongFloatNumber
{
	TEST_CLASS(test_constructor_LongFloatNumber)
	{
	public:

		TEST_METHOD(LFNConstructor_SimpleLongFloatNumber)
		{
			LongFloatNumber a("23458459484999494.748839");

			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 2,3,4,5,8,4,5,9,4,8,4,9,9,9,4,9,4 };
			vector<int> expected_FractPart = { 7,4,8,8,3,9 };

			Assert::AreEqual(expected_IntPart.size(), IntPart.size());
			Assert::AreEqual(expected_FractPart.size(), FractPart.size());

			for (int i = 0; i < IntPart.size(); ++i)
			{
				Assert::AreEqual(expected_IntPart[i], IntPart[i]);
			}
			for (int i = 0; i < FractPart.size(); ++i)
			{
				Assert::AreEqual(expected_FractPart[i], FractPart[i]);
			}
		}
		TEST_METHOD(LFNConstructor_SimpleLongFloatNumber_WithZeroFractionPart)
		{
			LongFloatNumber a("23458459484999494.0");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 2,3,4,5,8,4,5,9,4,8,4,9,9,9,4,9,4 };
			vector<int> expected_FractPart = { 0 };

			Assert::AreEqual(expected_IntPart.size(), IntPart.size());
			Assert::AreEqual(expected_FractPart.size(), FractPart.size());

			for (int i = 0; i < IntPart.size(); ++i)
			{
				Assert::AreEqual(expected_IntPart[i], IntPart[i]);
			}
			for (int i = 0; i < FractPart.size(); ++i)
			{
				Assert::AreEqual(expected_FractPart[i], FractPart[i]);
			}
		}
		TEST_METHOD(LFNConstructor_SimpleLongFloatNumber_WithZeroIntegerPart)
		{
			LongFloatNumber a("0.00028393344322");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 0 };
			vector<int> expected_FractPart = { 0,0,0,2,8,3,9,3,3,4,4,3,2,2 };

			Assert::AreEqual(expected_IntPart.size(), IntPart.size());
			Assert::AreEqual(expected_FractPart.size(), FractPart.size());

			for (int i = 0; i < IntPart.size(); ++i)
			{
				Assert::AreEqual(expected_IntPart[i], IntPart[i]);
			}
			for (int i = 0; i < FractPart.size(); ++i)
			{
				Assert::AreEqual(expected_FractPart[i], FractPart[i]);
			}
		}
		TEST_METHOD(LFNConstructor_ZeroNumber)
		{
			LongFloatNumber a("0.0");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 0 };
			vector<int> expected_FractPart = { 0 };

			Assert::AreEqual(expected_IntPart.size(), IntPart.size());
			Assert::AreEqual(expected_FractPart.size(), FractPart.size());

			for (int i = 0; i < IntPart.size(); ++i)
			{
				Assert::AreEqual(expected_IntPart[i], IntPart[i]);
			}
			for (int i = 0; i < FractPart.size(); ++i)
			{
				Assert::AreEqual(expected_FractPart[i], FractPart[i]);
			}
		}
	};
}
