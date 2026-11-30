/**
 * \file test6_constructor_LongFloatNumber.cpp
 * \brief Модульные тесты для проверки конструктора парсинга в вектора дробной и целой частей класса LongFloatNumber.
 *
 * Данный файл содержит набор тестов для проверки корректности работы конструктора парсинга в вектора дробной и целой частей для длинных чисел с плавающей точкой.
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

namespace test_constructor_LongFloatNumber
{
	/**
	 * \class test_constructor_LongFloatNumber
	 * \brief Класс с тестами конструктора парсинга в вектора дробной и целой частей LongFloatNumber.
	 *
	 * Каждый тестовый метод проверяет отдельный аспект работы конструктора парсинга в вектора дробной и целой частей.
	 */
	TEST_CLASS(test_constructor_LongFloatNumber)
	{
	public:
		/**
	 * \brief Проверяет конструктор LongFloatNumber для числа с ведущими нулями в целой части.
	 *
	 * Ожидается, что ведущие нули не влияют на разбиение на векторы, все цифры должны сохраняться.
	 */
		TEST_METHOD(LFNConstructor_Number_WithLeadingZeros)
		{
			LongFloatNumber a("000123.04500");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 0,0,0,1,2,3 };
			vector<int> expected_FractPart = { 0,4,5,0,0 };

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

		/**
		 * \brief Проверяет конструктор LongFloatNumber для большого числа только с дробной частью.
		 *
		 * Тестируется корректность, если целая часть состоит только из нуля, а дробная длинная.
		 */
		TEST_METHOD(LFNConstructor_LongFractionOnly)
		{
			LongFloatNumber a("0.9876543210123456789");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 0 };
			vector<int> expected_FractPart = { 9,8,7,6,5,4,3,2,1,0,1,2,3,4,5,6,7,8,9 };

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

		/**
		 * \brief Проверяет конструктор LongFloatNumber для минимального положительного числа.
		 *
		 * Число с одной цифрой в целой части и одной в дробной.
		 */
		TEST_METHOD(LFNConstructor_MinPositiveNumber)
		{
			LongFloatNumber a("1.1");
			vector<int> IntPart = a.getIntPart();
			vector<int> FractPart = a.getFractPart();

			vector<int> expected_IntPart = { 1 };
			vector<int> expected_FractPart = { 1 };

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
		/**
		 * \brief Проверяет корректность парсинга длинного числа с дробной частью.
		 *
		 * Тестирует работу конструктора LongFloatNumber для обычного длинного числа с ненулевой целой и дробной частью.
		 * Проверяется правильность разбиения числа на вектор целой и дробной части.
		 */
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
		/**
		 * \brief Проверяет конструктор LongFloatNumber для числа с нулевой дробной частью.
		 *
		 * Тестирует корректное формирование векторов, когда дробная часть равна нулю.
		 * Ожидается, что вся дробная часть будет содержать только один элемент — 0.
		 */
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
		/**
		 * \brief Проверяет конструктор LongFloatNumber для числа с нулевой целой частью.
		 *
		 * Тестирует парсинг числа, у которого вся целая часть равна нулю, а дробная — не нулевая.
		 * Ожидается, что вектор целой части будет содержать единственный ноль.
		 */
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
		/**
		 * \brief Проверяет конструктор LongFloatNumber для нулевого значения.
		 *
		 * Тестирует крайний случай: число "0.0".
		 * Ожидается, что оба вектора (целой и дробной части) будут содержать единственный ноль.
		 */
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
