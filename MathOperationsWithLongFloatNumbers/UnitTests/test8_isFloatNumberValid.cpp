/**
 * \file test8_isFloatNumberValid.cpp
 * \brief Модульные тесты для проверки метода валидации дробного числа класса Expression.
 *
 * Данный файл содержит набор тестов для проверки корректности работы метода валидации дробного числа.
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
#include "../MathOperationsWithLongFloatNumbers/Expression.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_isFloatNumberValid
{
	/**
	 * \class test_isFloatNumberValid
	 * \brief Класс с тестами метода валидации дробного числа.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы метода валидации дробного числа.
	 */
	TEST_CLASS(test_isFloatNumberValid)
	{
	public:
		/**
		 * \brief Проверяет валидацию корректного числа с плавающей точкой.
		 *
		 * Тестирует, что метод возвращает true для правильного формата длинного дробного числа.
		 */
		TEST_METHOD(isFloatNumberValid_SimpleFloatNumber)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("7868948894934.1189008393");

			bool expected_isFlNumValid = true;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		/**
		 * \brief Проверяет валидацию числа с нулевой целой частью без точки.
		 *
		 * Тестирует случай, когда строка содержит только ноль, без дробной части.
		 * Ожидается, что метод вернет false.
		 */
		TEST_METHOD(isFloatNumberValid_ZeroIntNumber)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("0");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		/**
		 * \brief Проверяет валидацию числа, если точка стоит в начале строки.
		 *
		 * Тестирует случай некорректного расположения десятичной точки (в начале числа).
		 * Метод должен вернуть false.
		 */
		TEST_METHOD(isFloatNumberValid_IntNumberPointInStart)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid(".7849480");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		/**
		 * \brief Проверяет валидацию числа, если точка стоит в конце строки.
		 *
		 * Тестирует случай, когда десятичная точка завершает строку числа.
		 * Ожидается, что метод вернет false.
		 */
		TEST_METHOD(isFloatNumberValid_IntNumberPointInEnd)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("7849480.");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
		/**
		 * \brief Проверяет валидацию строки с посторонними символами.
		 *
		 * Тестирует случай, когда строка содержит не только цифры и точку.
		 * Ожидается, что метод определит строку как некорректное число.
		 */
		TEST_METHOD(isFloatNumberValid_RandomChars)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			bool isFlNumValid = expr.isFloatNumberValid("hdbsjajbvbjnv.3333");

			bool expected_isFlNumValid = false;

			Assert::AreEqual(expected_isFlNumValid, isFlNumValid);
		}
	};
}
