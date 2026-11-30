/**
 * \file test2_operator_subtraction.cpp
 * \brief Модульные тесты для проверки оператора вычитания класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы оператора вычитания (-) для длинных чисел с плавающей точкой.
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

namespace test_operator_subtraction
{
	/**
	 * \class test_operator_subtraction
	 * \brief Класс с тестами оператора вычитания LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы оператора вычитания.
	 */

	TEST_CLASS(test_operator_subtraction)
	{
	public:
		/**
		 * \brief Проверяет вычитание простых чисел с плавающей точкой.
		 *
		 * Тестирует случай, когда оба числа имеют ненулевые целые и дробные части.
		 * Ожидается корректный результат для базовой операции вычитания.
		 */
		TEST_METHOD(Sub_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.1");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.1";

			Assert::AreEqual(expected_sub, sub);
		}
		/**
		 * \brief Проверяет вычитание чисел с нулевой целой частью.
		 *
		 * Тестирует корректность вычитания чисел, у которых целая часть равна нулю.
		 * Ожидается, что результат также будет корректным дробным числом.
		 */
		TEST_METHOD(Sub_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.045";

			Assert::AreEqual(expected_sub, sub);
		}
		/**
		 * \brief Проверяет вычитание чисел с нулевой дробной частью.
		 *
		 * Тестирует случай, когда у обоих чисел отсутствует дробная часть.
		 * Ожидается результат равный нулю при равных операндах.
		 */
		TEST_METHOD(Sub_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("55.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.0";

			Assert::AreEqual(expected_sub, sub);
		}
		/**
		 * \brief Проверяет вычитание больших длинных чисел с плавающей точкой.
		 *
		 * Тестирует корректность работы оператора вычитания для длинных чисел с большим количеством знаков.
		 * Проверяется точность результата и правильная обработка дробной части.
		 */
		TEST_METHOD(Sub_SimpleLongFloatNumbers)
		{
			LongFloatNumber a("595058404840985955.589589830393");
			LongFloatNumber b("4840985955.58958454940494049089830393");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "595058400000000000.00000528098805950910169607";

			Assert::AreEqual(expected_sub, sub);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с нулевой дробной частью.
		 *
		 * Тестирует работу вычитания, когда у обоих операндов дробная часть равна нулю.
		 * Ожидается корректный целый результат.
		 */
		TEST_METHOD(Sub_LongFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("554000000.0");
			LongFloatNumber b("505904.0");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "553494096.0";

			Assert::AreEqual(expected_sub, sub);
		}
		/**
		 * \brief Проверяет вычитание длинных чисел с нулевой целой частью.
		 *
		 * Тестирует случай, когда оба числа имеют только дробную часть.
		 * Проверяется точность результата для малых значений.
		 */
		TEST_METHOD(Sub_LongFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.554000000");
			LongFloatNumber b("0.505904");
			LongFloatNumber c = a - b;
			string sub = c.getResult();

			string expected_sub = "0.048096";

			Assert::AreEqual(expected_sub, sub);
		}
	};
}