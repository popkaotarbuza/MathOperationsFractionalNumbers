/**
 * \file test11_calculateExpr.cpp
 * \brief Модульные тесты для метода вычисления выражения (calculateExpr) класса Expression.
 *
 * Данный файл содержит тесты для проверки корректности работы метода calculateExpr с разными типами выражений,
 * включая простые и длинные числа, положительные и отрицательные результаты, а также работу с точностью.
 *
 * \note Данный файл предназначен только для модульного тестирования и не входит в состав основной программы.
 * \author Litvinov Pavel
 * \date June 2025
 */
#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/Expression.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_calculateExpr
{
	/**
	 * \class test_calculateExpr
	 * \brief Класс с тестами метода calculateExpr класса Expression.
	 *
	 * Каждый тестовый метод проверяет корректность вычисления результата выражения с длинной арифметикой
	 * для различных математических операций, включая сложение, вычитание, умножение, деление и возведение в степень.
	 */
	TEST_CLASS(test_calculateExpr)
	{
	public:
		/**
		 * \brief Проверяет сложение двух длинных чисел с плавающей точкой.
		 *
		 * Тестирует корректность вычисления суммы для чисел с большим количеством знаков.
		 */
		TEST_METHOD(calculateExpr_add_simpleLongFloatNumbers)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			string result = expr.calculateExpr();

			string expected_result = "23466328433894428.8677398393";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет сложение двух простых чисел.
		 *
		 * Тестирует базовый случай сложения для небольших чисел с плавающей точкой.
		 */
		TEST_METHOD(calculateExpr_add)
		{
			Expression expr("5.0 5.0 +");

			string result = expr.calculateExpr();

			string expected_result = "10.0";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с нулевыми дробными частями.
		 *
		 * Тестирует корректность вычисления разности, когда дробные части обоих операндов равны нулю.
		 * Ожидается отрицательный результат.
		 */
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_withZeroFractParts)
		{
			Expression expr("7868948894934.0 23458459484999494.0 -");

			string result = expr.calculateExpr();

			string expected_result = "-23450590536104560.0";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с нулевыми целыми частями.
		 *
		 * Тестирует случай, когда целая часть обоих операндов равна нулю, а дробные части различаются.
		 * Ожидается отрицательный результат.
		 */
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_withZeroIntParts)
		{
			Expression expr("0.1189008393 0.748839 -");

			string result = expr.calculateExpr();

			string expected_result = "-0.6299381607";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с отрицательным результатом.
		 *
		 * Тестирует случай, когда уменьшаемое меньше вычитаемого.
		 * Ожидается отрицательное значение результата.
		 */
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_negativeResult)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 -");

			string result = expr.calculateExpr();

			string expected_result = "-23450590536104560.6299381607";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с положительным результатом.
		 *
		 * Тестирует случай, когда уменьшаемое больше вычитаемого.
		 * Ожидается положительное значение результата.
		 */
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_positiveResult)
		{
			Expression expr("23458459484999494.748839 7868948894934.1189008393 -");

			string result = expr.calculateExpr();

			string expected_result = "23450590536104560.6299381607";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет умножение двух длинных чисел.
		 *
		 * Тестирует корректность вычисления произведения для больших чисел с плавающей точкой.
		 */
		TEST_METHOD(calculateExpr_mult_simpleLongFloatNumbers)
		{
			Expression expr("23458494.74 784934.1189 *");

			string result = expr.calculateExpr();

			string expected_result = "18413372899462.184586";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет деление длинных чисел с установленной точностью.
		 *
		 * Тестирует корректность вычисления частного при делении больших чисел с плавающей точкой.
		 */
		TEST_METHOD(calculateExpr_div_simpleLongFloatNumbers)
		{
			Expression expr("23458459484999494.748839 7868948894934.1189008393 10 /");

			string result = expr.calculateExpr();

			string expected_result = "2981.1426911288";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет деление одинаковых чисел с плавающей точкой.
		 *
		 * Тестирует случай деления числа на само себя.
		 * Ожидается результат "1.0".
		 */
		TEST_METHOD(calculateExpr_div)
		{
			Expression expr("2.7 2.7 2 /");

			string result = expr.calculateExpr();

			string expected_result = "1.0";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет деление длинных чисел с нулевыми дробными частями.
		 *
		 * Тестирует деление, когда дробные части обоих чисел равны нулю.
		 * Ожидается правильное вычисление результата.
		 */
		TEST_METHOD(calculateExpr_div_simpleLongFloatNumbers_withZeroFractParts)
		{
			Expression expr("23458459484999494.0 7868948894934.0 10 /");

			string result = expr.calculateExpr();

			string expected_result = "2981.1426911289";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет возведение длинного числа в большую целую степень.
		 *
		 * Тестирует корректность вычисления результата для длинного числа и большого показателя степени.
		 */
		TEST_METHOD(calculateExpr_exp_simpleLongFloatNumberToIntegerExponent)
		{
			Expression expr("23458494.74 29 ^");

			string result = expr.calculateExpr();

			string expected_result = "5479035298205232183424376408077033215758416116379866027756069734439757181648750157944424072946229849479008610730286804360150823202548805729885653313926104537915328506799065416408017388371942982430695677443784072560.3516699281220233401040735873020169631700521612057220481024";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет возведение простого числа в целую степень.
		 *
		 * Тестирует работу возведения в степень для небольших чисел.
		 */
		TEST_METHOD(calculateExpr_exp_simpleFloatNumberToIntegerExponent)
		{
			Expression expr("5.5 2 ^");

			string result = expr.calculateExpr();

			string expected_result = "30.25";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет возведение числа в целую степень, если основание — целое число с плавающей точкой.
		 *
		 * Тестирует корректность результата для случая, когда основание — целое, а степень — положительное число.
		 */
		TEST_METHOD(calculateExpr_exp_intFloatNumberToIntegerExponent)
		{
			Expression expr("485.3 5 ^");

			string result = expr.calculateExpr();

			string expected_result = "26918537243305.39493";

			Assert::AreEqual(expected_result, result);
		}
		/**
		 * \brief Проверяет возведение числа в отрицательную степень с установленной точностью.
		 *
		 * Тестирует случай возведения в отрицательную степень с контролем точности результата.
		 */
		TEST_METHOD(calculateExpr_exp_intFloatNumberToNegativeIntegerExponent)
		{
			Expression expr("485.3 -5 30 ^");

			string result = expr.calculateExpr();

			string expected_result = "0.000000000000037149121104219683";

			Assert::AreEqual(expected_result, result);
		}
	};
}
