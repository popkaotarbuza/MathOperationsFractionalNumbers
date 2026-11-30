/**
 * \file test3_operator_multiplication.cpp
 * \brief Модульные тесты для проверки оператора умножения класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы оператора умножения (*) для длинных чисел с плавающей точкой.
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

namespace test_operator_multiplication
{
	/**
	 * \class test_operator_multiplication
	 * \brief Класс с тестами оператора умножения LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы оператора умножения.
	 */
	TEST_CLASS(test_operator_multiplication)
	{
	public:
		/**
		 * \brief Проверяет умножение простых чисел с плавающей точкой.
		 *
		 * Тестирует случай, когда оба множителя имеют ненулевые целые и дробные части.
		 * Ожидается корректный результат произведения для базовой операции умножения.
		 */
		TEST_METHOD(Mult_SimpleFloatNumbers)
		{
			LongFloatNumber a("5.1");
			LongFloatNumber b("5.0");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "25.5";

			Assert::AreEqual(expected_sum, sum);
		}
		/**
		 * \brief Проверяет умножение чисел с нулевой целой частью.
		 *
		 * Тестирует корректность умножения чисел, у которых целая часть равна нулю.
		 * Ожидается, что результат также будет корректным малым дробным числом.
		 */
		TEST_METHOD(Mult_SimpleFloatNumbers_WithZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("0.005");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "0.00025";

			Assert::AreEqual(expected_sum, sum);
		}
		/**
		 * \brief Проверяет умножение чисел с нулевой дробной частью.
		 *
		 * Тестирует случай, когда у одного или обоих множителей отсутствует дробная часть.
		 * Ожидается корректный целый результат.
		 */
		TEST_METHOD(Mult_SimpleFloatNumbers_WithZeroFractPart)
		{
			LongFloatNumber a("56.0");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a * b;
			string sum = c.getResult();

			string expected_sum = "3080.0";

			Assert::AreEqual(expected_sum, sum);
		}
		/**
		 * \brief Проверяет умножение больших длинных чисел с плавающей точкой.
		 *
		 * Тестирует корректность работы оператора умножения для длинных чисел с большим количеством знаков.
		 * Проверяется точность результата и правильная обработка дробной части.
		 */
		TEST_METHOD(Mult_LongFloatNumbers)
		{
			LongFloatNumber a("99999.999");
			LongFloatNumber b("88888.888");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "8888888711.111112";

			Assert::AreEqual(expected_mult, mult);
		}
		/**
		 * \brief Проверяет умножение числа с нулевой дробной частью и числа с нулевой целой частью.
		 *
		 * Тестирует работу умножения для комбинации числа вида 0.XX и числа вида XX.0.
		 * Ожидается корректный дробный результат.
		 */
		TEST_METHOD(Mult_ZeroFractPartAndZeroIntPart)
		{
			LongFloatNumber a("0.05");
			LongFloatNumber b("55.0");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "2.75";

			Assert::AreEqual(expected_mult, mult);
		}
		/**
		 * \brief Проверяет умножение очень малых чисел.
		 *
		 * Тестирует работу умножения для чисел, близких к нулю, с целью проверки точности и обработки очень малых значений.
		 * Ожидается корректный и точный результат.
		 */
		TEST_METHOD(Mult_VerySmallNumbers)
		{
			LongFloatNumber a("0.0001");
			LongFloatNumber b("0.0001");
			LongFloatNumber c = a * b;
			string mult = c.getResult();

			string expected_mult = "0.00000001";

			Assert::AreEqual(expected_mult, mult);
		}

	};
}
