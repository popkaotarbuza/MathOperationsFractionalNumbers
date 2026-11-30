/**
 * \file test1_operator_addition.cpp
 * \brief Модульные тесты для проверки оператора сложения класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы оператора сложения (+) для длинных чисел с плавающей точкой.
 * Каждый тест проверяет отдельный случай: обычное сложение, сложение с нулевой целой частью, сложение с нулевой дробной частью и др.
 *
 * Тесты реализованы с использованием Microsoft Visual Studio CppUnitTestFramework.
 *
 * \note Данный файл предназначен только для модульного тестирования и не входит в состав основной программы.
 * \author Litvinov Pavel
 * \date June 2025
 */

#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/LongFloatNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_operator_addition
{
	/**
	 * \class test_operator_addition
	 * \brief Класс с тестами оператора сложения LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы оператора сложения.
	 */
	TEST_CLASS(test_operator_addition)
	{
	public:
		/**
		 * \brief Проверяет корректность сложения двух простых дробных чисел.
		 *
		 * Два числа: "5.0" и "5.0". Ожидаемый результат — "10.0".
		 */
		TEST_METHOD(Add_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.0");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "10.0";

			Assert::AreEqual(expected_add, add);
		}
		/**
		 * \brief Проверяет корректность сложения дробных чисел с нулевой целой частью.
		 *
		 * Числа: "0.05" и "0.005". Ожидаемый результат — "0.055".
		 */
		TEST_METHOD(Add_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "0.055";

			Assert::AreEqual(expected_add, add);
		}
		/**
		 * \brief Проверяет корректность сложения дробных чисел с нулевой дробной частью.
		 *
		 * Числа: "55.0" и "55.0". Ожидаемый результат — "110.0".
		 */
		TEST_METHOD(Add_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("55.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "110.0";

			Assert::AreEqual(expected_add, add);
		}
		/**
		 * \brief Проверяет корректность сложения двух длинных дробных чисел.
		 *
		 * Числа: "9999999.99999" и "1.00001". Ожидаемый результат — "10000001.0".
		 */
		TEST_METHOD(Add_LongFloatNumbers)
		{
			LongFloatNumber a("9999999.99999");
			LongFloatNumber b("1.00001");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "10000001.0";

			Assert::AreEqual(expected_add, add);
		}
		/**
		 * \brief Проверяет корректность сложения длинных дробных чисел с нулевой дробной частью.
		 *
		 * Числа: "99999.0" и "1000001.0". Ожидаемый результат — "1100000.0".
		 */
		TEST_METHOD(Add_LongFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("99999.0");
			LongFloatNumber b("1000001.0");
			LongFloatNumber c = a + b;
			string add = c.getResult();

			string expected_add = "1100000.0";

			Assert::AreEqual(expected_add, add);
		}
		/**
		 * \brief Проверяет корректность сложения длинных дробных чисел с нулевой целой частью.
		 *
		 * Числа: "0.99999" и "0.000001". Ожидаемый результат — "0.999991".
		 */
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
