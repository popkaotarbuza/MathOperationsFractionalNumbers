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
	TEST_CLASS(test_constructor_Expression)
	{
	public:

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
		TEST_METHOD(EXPRConstructor_InDivisionMoreThanThreeOperands)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 52 738 /");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Division;
			string expected_errorAttribute = "7868948894934.1189008393 23458459484999494.748839 52 738 /";
			ErrorType expected_errorType = OnlyThreeOperands;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "23458459484999494.748839";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}

		TEST_METHOD(EXPRConstructor_DivisionByZero)
		{
			Expression expr("7868948894934.1189008393 0.000 52 /");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Division;
			string expected_errorAttribute = "7868948894934.1189008393 0.000 52 /";
			ErrorType expected_errorType = DivisionByZero;
			string expected_firstOperand = "7868948894934.1189008393";
			string expected_secondOperand = "0.000";
			int expected_precision = 0;

			Assert::AreEqual(expected_typeOper, typeOper);
			Assert::AreEqual(expected_errorAttribute, errorAttribute);
			Assert::AreEqual(expected_errorType, errorType);
			Assert::AreEqual(expected_firstOperand, firstOperand);
			Assert::AreEqual(expected_secondOperand, secondOperand);
			Assert::AreEqual(expected_precision, precision);
		}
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

		TEST_METHOD(EXPRConstructor_OnlyThreeOperandsInExponentiation_NegativeExponent)
		{
			Expression expr("7868948894934.1189008393 -52 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "7868948894934.1189008393 -52 ^";
			ErrorType expected_errorType = OnlyThreeOperands;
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

		TEST_METHOD(EXPRConstructor_OnlyTwoOperandsInExponentiation_PositiveExponent)
		{
			Expression expr("7868948894934.1189008393 52 333 ^");

			ExpressionType typeOper = expr.getTypeOper();
			string errorAttribute = expr.getErrorAttribute();
			ErrorType errorType = expr.getErrorType();
			string firstOperand = expr.getFirstOperand();
			string secondOperand = expr.getSecondOperand();
			int precision = expr.getPrecision();

			ExpressionType expected_typeOper = Exponentiation;
			string expected_errorAttribute = "7868948894934.1189008393 52 333 ^";
			ErrorType expected_errorType = OnlyTwoOperands;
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
