/**
 * \file test5_operator_exponentation.cpp
 * \brief Модульные тесты для проверки оператора возведения в степень класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы оператора возведения в степень (^) для длинных чисел с плавающей точкой.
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

namespace test_operator_exponentation
{
	/**
	 * \class test_operator_exponentation
	 * \brief Класс с тестами оператора возведения в степень LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы оператора возведения в степень.
	 */
	TEST_CLASS(test_operator_exponentation)
	{
	public:
		/**
		 * \brief Проверяет возведение дробного числа в целую степень.
		 *
		 * Тестирует корректность возведения в степень числа с дробной и целой частью.
		 * Ожидается правильный результат для базовой операции.
		 */
		TEST_METHOD(Exp_FloatNumber_ToPower)
		{
			LongFloatNumber a("5.5");
			LongFloatNumber b("3");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "166.375";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение числа с нулевой целой частью в степень.
		 *
		 * Тестирует работу оператора возведения в степень для числа вида 0.xx.
		 * Ожидается корректный малый дробный результат.
		 */
		TEST_METHOD(Exp_FloatNumber_ZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("2");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "0.0025";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение числа с нулевой дробной частью в степень.
		 *
		 * Тестирует случай, когда основание — целое число с нулевой дробной частью.
		 * Ожидается целый результат (или дробный с .0).
		 */
		TEST_METHOD(Exp_FloatNumber_ZeroFractPart)
		{
			LongFloatNumber a("5.0000000");
			LongFloatNumber b("4");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "625.0";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение большого длинного числа в степень.
		 *
		 * Тестирует работу оператора с длинным числом, имеющим большую целую и дробную часть.
		 * Ожидается корректный и точный результат.
		 */
		TEST_METHOD(Exp_LongFloatNumber)
		{
			LongFloatNumber a("57484793.393");
			LongFloatNumber b("2");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "3304501471435896.452449";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение любого числа в нулевую степень.
		 *
		 * Тестирует базовое математическое правило: любое число в степени 0 равно 1.
		 */
		TEST_METHOD(Exp_AnyNumber_ToZero)
		{
			LongFloatNumber a("99.99");
			LongFloatNumber b("0");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "1.0";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение двойки в сотую степень.
		 *
		 * Тестирует корректность и производительность при работе с большими степенями.
		 * Ожидается правильный огромный результат без переполнения.
		 */
		TEST_METHOD(Exp_Two_ToPower_100)
		{
			LongFloatNumber a("2.0");
			LongFloatNumber b("100");
			LongFloatNumber c = a ^ b;
			string exp = c.getResult();

			string expected_exp = "1267650600228229401496703205376.0";

			Assert::AreEqual(expected_exp, exp);
		}
		/**
		 * \brief Проверяет возведение большого дробного числа в третью степень.
		 *
		 * Тестирует работу оператора возведения в степень для длинного числа с дробной частью и большой степенью.
		 * Ожидается корректный результат с высокой точностью.
		 */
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
