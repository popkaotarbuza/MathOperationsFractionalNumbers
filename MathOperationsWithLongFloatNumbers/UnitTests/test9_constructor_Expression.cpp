/**
 * \file test9_constructor_Expression.cpp
 * \brief Модульные тесты для конструктора класса Expression и проверки корректности разбора выражения.
 *
 * Данный файл содержит набор тестов для проверки обработки валидных и невалидных входных строк в конструкторе Expression,
 * включая работу с различными операторами, операндами и обработку ошибок.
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

namespace Microsoft {
	namespace VisualStudio {
		namespace CppUnitTestFramework {

			template<>
			inline std::wstring ToString<ExpressionType>(const ExpressionType& value) {
				switch (value) {
				case ExpressionType::Unknown: return L"Unknown";
				case ExpressionType::Addition: return L"Addition";
				case ExpressionType::Subtraction: return L"Subtraction";
				case ExpressionType::Multiplication: return L"Multiplication";
				case ExpressionType::Division: return L"Division";
				case ExpressionType::Exponentiation: return L"Exponentiation";
				default: return L"Invalid ExpressionType";
				}
			}

			template<>
			inline std::wstring ToString<ErrorType>(const ErrorType& value) {
				switch (value) {
				case ErrorType::NoError: return L"NoError";\
				case ErrorType::OnlyTwoOperands: return L"OnlyTwoOperands";
				case ErrorType::OnlyThreeOperands: return L"OnlyThreeOperands";
				case ErrorType::OperandOutOfRange: return L"OperandOutOfRange";
				case ErrorType::UnsupportedOperator: return L"UnsupportedOperator";
				case ErrorType::InvalidExponentRange: return L"InvalidExponentRange";
				case ErrorType::InvalidPrecisionRange: return L"InvalidPrecisionRange";
				case ErrorType::DivisionByZero: return L"DivisionByZero";
				default: return L"Invalid ErrorType";
				}
			}

		}
	}
} 

namespace test_constructor_Expression
{
	/**
	 * \class test_constructor_Expression
	 * \brief Класс с тестами конструктора Expression.
	 *
	 * Каждый тестовый метод проверяет корректность разбора входной строки и обработку ошибок для различных математических выражений.
	 */
	TEST_CLASS(test_constructor_Expression)
	{
	public:
		/**
		 * \brief Проверяет корректное создание Expression с операцией сложения и валидными операндами.
		 *
		 * Тестирует базовый случай корректного парсинга выражения с двумя валидными операндами и оператором сложения.
		 * Ожидается успешное создание объекта без ошибок.
		 */
		TEST_METHOD(EXPRConstructor_defaultAddition)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();

			ExpressionType expected_typeOper = Addition;
			string expected_errorAttribute = "";
			ErrorType expected_errorType = NoError;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "23458459484999494.748839";

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
		}
		/**
		 * \brief Проверяет обработку неподдерживаемого оператора.
		 *
		 * Тестирует случай, когда строка выражения содержит неподдерживаемый оператор.
		 * Ожидается установка соответствующего кода ошибки.
		 */
		TEST_METHOD(EXPRConstructor_UnsupportedOperator)
		{
			Expression expr("dnksn 23458459484999494.748839+");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();

			ExpressionType expected_typeOper = Unknown;
			string expected_errorAttribute = "23458459484999494.748839+";
			ErrorType expected_errorType = UnsupportedOperator;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
		}
		/**
		 * \brief Проверяет обработку невалидного первого операнда.
		 *
		 * Тестирует ситуацию, когда первый операнд не является корректным числом.
		 * Ожидается срабатывание ошибки OperandOutOfRange.
		 */
		TEST_METHOD(EXPRConstructor_FirstOperandOutOfRange)
		{
			Expression expr("dnksn 23458459484999494.748839 +");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();

			ExpressionType expected_typeOper = Addition;
			string expected_errorAttribute = "dnksn";
			ErrorType expected_errorType = OperandOutOfRange;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
		}
		/**
		 * \brief Проверяет обработку невалидного второго операнда.
		 *
		 * Тестирует ситуацию, когда второй операнд некорректен.
		 * Ожидается установка ошибки OperandOutOfRange.
		 */
		TEST_METHOD(EXPRConstructor_SecondOperandOutOfRange)
		{
			Expression expr("7868948894934.1189008393 fjsnvsnv.9484 +");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();

			ExpressionType expected_typeOper = Addition;
			string expected_errorAttribute = "fjsnvsnv.9484";
			ErrorType expected_errorType = OperandOutOfRange;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
		}
		/**
		 * \brief Проверяет обработку случая с более чем двумя операндами для сложения или вычитания.
		 *
		 * Тестирует ошибку OnlyTwoOperands при превышении числа операндов для операций сложения/вычитания.
		 */
		TEST_METHOD(EXPRConstructor_InAdditionMoreThanTwoOperands)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 588359[0 -");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();

			ExpressionType expected_typeOper = Subtraction;
			string expected_errorAttribute = "7868948894934.1189008393 23458459484999494.748839 588359[0 -";
			ErrorType expected_errorType = OnlyTwoOperands;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "23458459484999494.748839";

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
		}
		/**
		 * \brief Проверяет обработку случая с более чем тремя операндами для деления.
		 *
		 * Тестирует ошибку OnlyThreeOperands при превышении числа операндов для операции деления.
		 */
		TEST_METHOD(EXPRConstructor_InDivisionMoreThanThreeOperands)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 52 738 /");

			ExpressionType typeOper = expr.getTypeOper();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Division;
			ErrorType expected_errorType = OnlyThreeOperands;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "23458459484999494.748839";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет обработку случая деления на ноль.
		 *
		 * Тестирует корректную установку ошибки DivisionByZero при попытке деления на ноль.
		 */
		TEST_METHOD(EXPRConstructor_DivisionByZero)
		{
			Expression expr("7868948894934.1189008393 0.000 52 /");

			ExpressionType typeOper = expr.getTypeOper();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Division;
			ErrorType expected_errorType = DivisionByZero;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "0.000";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет обработку невалидного значения точности в делении.
		 *
		 * Тестирует установку ошибки InvalidPrecisionRange при передаче некорректной точности.
		 */
		TEST_METHOD(EXPRConstructor_InvalidPrecisionRangeInDivision)
		{
			Expression expr("7868948894934.1189008393 798484.894748 54ddd8942 /");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Division;
			string expected_errorAttribute = "54ddd8942";
			ErrorType expected_errorType = InvalidPrecisionRange;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "798484.894748";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет ошибку при отсутствии показателя степени (экспоненты).
		 *
		 * Тестирует ошибку InvalidExponentRange, если показатель степени не передан.
		 */
		TEST_METHOD(EXPRConstructor_InvalidExponentRange_EmptyExponent)
		{
			Expression expr("7868948894934.1189008393 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "";
			ErrorType expected_errorType = InvalidExponentRange;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "^";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет ошибку некорректного положительного показателя степени.
		 *
		 * Тестирует обработку ситуации, когда показатель степени содержит недопустимые символы.
		 */
		TEST_METHOD(EXPRConstructor_InvalidExponentRange_PositiveExponent)
		{
			Expression expr("7868948894934.1189008393 54ddd8942 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "54ddd8942";
			ErrorType expected_errorType = InvalidExponentRange;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "54ddd8942";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет ошибку некорректного отрицательного показателя степени.
		 *
		 * Тестирует обработку строки с некорректным отрицательным показателем степени.
		 */
		TEST_METHOD(EXPRConstructor_InvalidExponentRange_NegativeExponent)
		{
			Expression expr("7868948894934.1189008393 -54ddd8942 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "-54ddd8942";
			ErrorType expected_errorType = InvalidExponentRange;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "54ddd8942";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет ошибку при недостаточном числе операндов для возведения в отрицательную степень.
		 *
		 * Тестирует установку ошибки OnlyThreeOperands при нехватке операндов в операции возведения в отрицательную степень.
		 */
		TEST_METHOD(EXPRConstructor_OnlyThreeOperandsInExponentiation_NegativeExponent)
		{
			Expression expr("7868948894934.1189008393 -52 ^");

			ExpressionType typeOper = expr.getTypeOper();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			ErrorType expected_errorType = OnlyThreeOperands;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "52";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет ошибку при лишнем числе операндов для возведения в положительную степень.
		 *
		 * Тестирует ошибку OnlyTwoOperands при превышении числа операндов для возведения в положительную степень.
		 */
		TEST_METHOD(EXPRConstructor_OnlyTwoOperandsInExponentiation_PositiveExponent)
		{
			Expression expr("7868948894934.1189008393 52 333 ^");

			ExpressionType typeOper = expr.getTypeOper();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			ErrorType expected_errorType = OnlyTwoOperands;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "52";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
		/**
		 * \brief Проверяет обработку некорректной точности при возведении в отрицательную степень.
		 *
		 * Тестирует установку ошибки InvalidPrecisionRange при передаче некорректной точности в возведении в степень.
		 */
		TEST_METHOD(EXPRConstructor_InvalidPrecisionRangeInExponentiation_NegativeExponent)
		{
			Expression expr("7868948894934.1189008393 -52 3883 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "3883";
			ErrorType expected_errorType = InvalidPrecisionRange;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "52";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
	};
}
