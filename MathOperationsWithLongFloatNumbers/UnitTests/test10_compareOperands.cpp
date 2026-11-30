/**
 * \file test10_compareOperands.cpp
 * \brief Модульные тесты для метода сравнения операндов (compareOperands) класса Expression.
 *
 * Данный файл содержит набор тестов для проверки корректности сравнения строковых представлений чисел с плавающей точкой разного размера, включая нули и очень малые значения.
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

namespace test_compareOperands
{
	/**
	 * \class test_compareOperands
	 * \brief Класс с тестами метода compareOperands класса Expression.
	 *
	 * Каждый тестовый метод проверяет корректность сравнения чисел с плавающей точкой — как обычных, так и очень малых значений, а также граничные случаи.
	 */
	TEST_CLASS(test_compareOperands)
	{
	public:
		/**
		 * \brief Проверяет сравнение двух нулей.
		 *
		 * Тестирует случай, когда оба операнда равны нулю ("0.0" и "0.0").
		 * Ожидается, что результат сравнения будет 0 (равенство).
		 */
		TEST_METHOD(cmp_CompareZeros)
		{
			Expression expr("0.0 0.0 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 0;

			Assert::AreEqual(expected_cmp, cmp);
		}
		/**
		 * \brief Проверяет сравнение двух положительных чисел: первый больше второго.
		 *
		 * Тестирует работу метода, когда первый операнд больше второго.
		 * Ожидается, что результат сравнения будет 1.
		 */
		TEST_METHOD(cmp_CompareSimpleFloatNumbers_FirstBiggerThanSecond)
		{
			Expression expr("2349.949 84.90393 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		/**
		 * \brief Проверяет сравнение двух положительных чисел: второй больше первого.
		 *
		 * Тестирует работу метода, когда второй операнд больше первого.
		 * Ожидается, что результат сравнения будет -1.
		 */
		TEST_METHOD(cmp_CompareSimpleFloatNumbers_SecondBiggerThanFirst)
		{
			Expression expr("84.90393 2349.949 +");
			int cmp = expr.compareOperands();

			int expected_cmp = -1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		/**
		 * \brief Проверяет сравнение очень малых положительных чисел: первый больше второго.
		 *
		 * Тестирует работу метода с числами, близкими к нулю, когда первый операнд больше второго.
		 * Ожидается, что результат сравнения будет 1.
		 */
		TEST_METHOD(cmp_CompareSimpleLongSmallFloatNumbers_FirstBiggerThanSecond)
		{
			Expression expr("0.00000002 0.00000000000004 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 1;

			Assert::AreEqual(expected_cmp, cmp);
		}
		/**
		 * \brief Проверяет сравнение очень малых положительных чисел: числа равны.
		 *
		 * Тестирует ситуацию, когда оба операнда — очень малые и равные друг другу числа.
		 * Ожидается, что результат сравнения будет 0.
		 */
		TEST_METHOD(cmp_CompareSimpleLongSmallFloatNumbers_Equal)
		{
			Expression expr("0.00000000000004322 0.00000000000004322 +");
			int cmp = expr.compareOperands();

			int expected_cmp = 0;

			Assert::AreEqual(expected_cmp, cmp);
		}
	};
}
