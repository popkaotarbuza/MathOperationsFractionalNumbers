/**
 * \file test4_operator_division.cpp
 * \brief Модульные тесты для проверки оператора деления класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы оператора деления (/) для длинных чисел с плавающей точкой.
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

namespace test_operator_division
{
	/**
	 * \class test_operator_division
	 * \brief Класс с тестами оператора деления LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы оператора деления.
	 */
	TEST_CLASS(test_operator_division)
	{
	public:
		/**
		 * \brief Проверяет деление простых чисел с плавающей точкой.
		 *
		 * Тестирует случай, когда оба числа имеют ненулевые целые и дробные части, а также установлена высокая точность результата.
		 * Ожидается корректное целое значение.
		 */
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
		/**
		 * \brief Проверяет деление чисел с нулевой целой частью.
		 *
		 * Тестирует деление дробных чисел, у которых целая часть равна нулю.
		 * Ожидается корректное дробное значение результата.
		 */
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
		/**
		 * \brief Проверяет деление чисел с нулевой дробной частью.
		 *
		 * Тестирует деление чисел, у которых отсутствует дробная часть.
		 * Ожидается корректный целый результат.
		 */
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
		/**
		 * \brief Проверяет деление больших длинных чисел с плавающей точкой.
		 *
		 * Тестирует корректность деления для длинных чисел с большим количеством знаков, с установленной точностью.
		 * Ожидается корректный дробный результат.
		 */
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
		/**
		 * \brief Проверяет деление длинных чисел с нулевой дробной частью.
		 *
		 * Тестирует деление чисел, у которых дробная часть равна нулю.
		 * Ожидается корректное целое или дробное значение.
		 */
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
		/**
		 * \brief Проверяет деление длинных чисел с нулевой целой частью.
		 *
		 * Тестирует деление чисел, у которых целая часть равна нулю, а дробная часть — длинная.
		 * Ожидается корректный очень малый дробный результат.
		 */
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
		/**
		 * \brief Проверяет деление единицы на большое число с плавающей точкой.
		 *
		 * Тестирует граничный случай: деление 1.0 на большое число, при этом ожидается очень малое значение результата.
		 */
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
		/**
		 * \brief Проверяет деление единицы на очень большое длинное число.
		 *
		 * Тестирует граничный случай деления с высокой точностью, ожидается очень малое значение результата.
		 */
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
		/**
		 * \brief Проверяет деление очень больших длинных чисел с плавающей точкой.
		 *
		 * Тестирует деление двух чрезвычайно больших чисел, с высокой точностью.
		 * Ожидается корректный результат и отсутствие переполнения.
		 */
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
