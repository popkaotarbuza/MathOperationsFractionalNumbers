#include "pch.h"
#include "CppUnitTest.h"
#include "../MathOperationsWithLongFloatNumbers/Expression.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace test_calculateExpr
{
	TEST_CLASS(test_calculateExpr)
	{
	public:
		TEST_METHOD(calculateExpr_add_simpleLongFloatNumbers)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 +");

			string result = expr.calculateExpr();

			string expected_result = "23466328433894428.8677398393";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_add)
		{
			Expression expr("5.0 5.0 +");

			string result = expr.calculateExpr();

			string expected_result = "10.0";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_withZeroFractParts)
		{
			Expression expr("7868948894934.0 23458459484999494.0 -");

			string result = expr.calculateExpr();

			string expected_result = "-23450590536104560.0";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_withZeroIntParts)
		{
			Expression expr("0.1189008393 0.748839 -");

			string result = expr.calculateExpr();

			string expected_result = "-0.6299381607";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_negativeResult)
		{
			Expression expr("7868948894934.1189008393 23458459484999494.748839 -");

			string result = expr.calculateExpr();

			string expected_result = "-23450590536104560.6299381607";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_sub_simpleLongFloatNumbers_positiveResult)
		{
			Expression expr("23458459484999494.748839 7868948894934.1189008393 -");

			string result = expr.calculateExpr();

			string expected_result = "23450590536104560.6299381607";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_mult_simpleLongFloatNumbers)
		{
			Expression expr("23458494.74 784934.1189 *");

			string result = expr.calculateExpr();

			string expected_result = "18413372899462.184586";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_div_simpleLongFloatNumbers)
		{
			Expression expr("23458459484999494.748839 7868948894934.1189008393 10 /");

			string result = expr.calculateExpr();

			string expected_result = "2981.1426911288";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_div)
		{
			Expression expr("2.7 2.7 2 /");

			string result = expr.calculateExpr();

			string expected_result = "1.0";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_div_simpleLongFloatNumbers_withZeroFractParts)
		{
			Expression expr("23458459484999494.0 7868948894934.0 10 /");

			string result = expr.calculateExpr();

			string expected_result = "2981.1426911289";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_exp_simpleLongFloatNumberToIntegerExponent)
		{
			Expression expr("23458494.74 29 ^");

			string result = expr.calculateExpr();

			string expected_result = "5479035298205232183424376408077033215758416116379866027756069734439757181648750157944424072946229849479008610730286804360150823202548805729885653313926104537915328506799065416408017388371942982430695677443784072560.3516699281220233401040735873020169631700521612057220481024";

			Assert::AreEqual(expected_result, result);
		}
		TEST_METHOD(calculateExpr_exp_simpleFloatNumberToIntegerExponent)
		{
			Expression expr("5.5 2 ^");

			string result = expr.calculateExpr();

			string expected_result = "30.25";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_exp_intFloatNumberToIntegerExponent)
		{
			Expression expr("485.3 5 ^");

			string result = expr.calculateExpr();

			string expected_result = "26918537243305.39493";

			Assert::AreEqual(expected_result, result);
		}

		TEST_METHOD(calculateExpr_exp_intFloatNumberToNegativeIntegerExponent)
		{
			Expression expr("485.3 -5 30 ^");

			string result = expr.calculateExpr();

			string expected_result = "0.000000000000037149121104219683";

			Assert::AreEqual(expected_result, result);
		}
	};
}
