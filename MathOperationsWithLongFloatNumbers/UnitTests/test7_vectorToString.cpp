/**
 * \file test7_vectorToString.cpp
 * \brief Модульные тесты для проверки метода преобразования целой и дробной частей (их векторов) в строку выражения с учетом точки-разделителя класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы метода преобразования целой и дробной частей (их векторов) в строку выражения с учетом точки-разделителя для длинных чисел с плавающей точкой.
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

namespace test_vectorToString
{
	/**
	 * \class test_vectorToString
	 * \brief Класс с тестами метода преобразования целой и дробной частей (их векторов) в строку выражения с учетом точки-разделителя.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы метода преобразования целой и дробной частей (их векторов) в строку выражения с учетом точки-разделителя.
	 */
	TEST_CLASS(test_vectorToString)
	{
	public:
		/**
		 * \brief Проверяет преобразование длинного числа с ненулевой целой и дробной частью в строку.
		 *
		 * Тестирует корректность преобразования векторов целой и дробной части в строковое представление для обычного длинного числа.
		 */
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
		/**
		 * \brief Проверяет преобразование нулевого числа в строку.
		 *
		 * Тестирует случай, когда оба вектора (целой и дробной части) содержат только нули.
		 * Ожидается, что строковое представление будет "0.0".
		 */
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
		/**
		 * \brief Проверяет преобразование длинного числа с нулевой дробной частью в строку.
		 *
		 * Тестирует случай, когда дробная часть числа содержит только ноль.
		 * Ожидается корректное строковое представление с ".0" в конце.
		 */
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
		/**
		 * \brief Проверяет преобразование длинного числа с нулевой целой частью в строку.
		 *
		 * Тестирует работу метода для числа, у которого вся целая часть равна нулю, а дробная часть содержит ненулевые значения.
		 * Ожидается корректный результат в виде строки с ведущими нулями после точки.
		 */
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
