/**
 * \file Expression.h
 * \brief Класс Expression для парсинга и вычисления математических выражений с длинной арифметикой.
 *
 * Поддерживаются операции: сложение, вычитание, умножение, деление (с точностью), возведение в степень.
 */

#ifndef EXPRESSION_H
#define EXPRESSION_H

#include <iostream>
#include <vector>
#include <sstream>
#include <map>
#include "LongFloatNumber.h"
#include "Error.h"

using namespace std;

/**
 * \enum ExpressionType
 * \brief Перечисление поддерживаемых математических операций.
 */
enum ExpressionType {
	Unknown,									/// Неизвестная операция
	Addition,									/// Операция сложения
	Subtraction,								/// Операция вычитания
	Multiplication,								/// Операция умножения
	Division,									/// Операция деления
	Exponentiation								/// Операция возведения в степень
};

/**
 * \class Expression
 * \brief Класс для разбора на операнды и операцию и вычисления выражений с длинными дробными числами.
 */
class Expression
{
public:
	/**
	 * \brief Конструктор, парсит строку выражения и определяет операцию и операнды.
	 * \param [in] inputStr строка с выражением (например, "2.5 3.1 +")
	 */
	explicit Expression(const string& inputStr);

	/**
	 * \brief Вычисляет выражение, возвращает результат в виде строки.
	 * \return строка с результатом вычисления
	 */
	string calculateExpr();	

	/**
	 * \brief Сравнивает два дробных числа-строки.
	 * \return +1, если первое больше второго; -1, если меньше; 0, если равны
	 */
	int compareOperands();

	/**
	 * \brief Проверяет валидность дробного числа.
	 * \param [in] operand строка-операнд
	 * \return true — если корректно; false — если невалидно
	 */
	bool isFloatNumberValid(const string& operand);

	/**
	 * \brief Проверка допустимости основания и степени при возведении в степень (нулевые и нечисловые значения, диапазон степени).
	 * \param [in] tokens - вектор токенов, описывающих выражение (операнд, степень и т.д.).
	 * \return true — если основание и степень валидны, иначе false (и устанавливается errorType)
	 */
	bool validateExponentBase(const vector<string>& tokens);

	/**
	 * \brief Проверка корректности точности и числа токенов для возведения в степень.
	 * \param [in] tokens Вектор токенов, описывающих выражение (операнд, степень, [точность]).
	 * \return true — если количество токенов и точность валидны, иначе false (и устанавливается errorType).
	 */
	bool validateExponentPrecision(const vector<string>& tokens);


	/**
	 * \brief Проверка корректности деления: количества аргументов, деления на ноль и точности
	 * \param [in] tokens - список токенов из строки
	 * \return true - если ошибок нет
	 * \return false- если возникла ошибка
	 */
	bool validateDivision(const vector<string>& tokens);

	/**
	 * \brief Парсинг строки на строковые токены
	 * \param [in] inputStr - входная стока выражения
	 * \param [in,out] tokens - список токенов из строки
	 * \return true - если ошибок нет
	 * \return false- если возникла ошибка
	 */
	bool parseInputStrToTokens(vector<string>& tokens, const string& inputStr);

	/**
	 * \brief Выполнение операции сложения, учитывая, при наличии, знаки операндов
	 * \param [in] firstOp - первый операнд
	 * \param [in] secondOp - второй операнд
	 * \param [in] cmp - признак сравнения модульных значений операндов
	 * \param [in] resultStr - строка со знаком результата
	 * \return строка с результатом вычисления сложения двух операндов
	 */
	string performAddition(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr, int cmp);

	/**
	 * \brief Выполнение операции вычитания, учитывая, при наличии, знаки операндов
	 * \param [in] firstOp - первый операнд
	 * \param [in] secondOp - второй операнд
	 * \param [in] cmp - признак сравнения модульных значений операндов
	 * \param [in] resultStr - строка со знаком результата
	 * \return строка с результатом вычисления вычитания двух операндов
	 */
	string performSubtraction(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr, int cmp);

	/**
	 * \brief Выполнение операции умножения, учитывая, при наличии, знаки операндов
	 * \param [in] firstOp - первый операнд
	 * \param [in] secondOp - второй операнд
	 * \param [in] resultStr - строка со знаком результата
	 * \return строка с результатом вычисления умножения двух операндов
	 */
	string performMultiplication(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr);

	/**
	 * \brief Выполнение операции деления, учитывая, при наличии, знаки операндов
	 * \param [in] firstOp - первый операнд
	 * \param [in] secondOp - второй операнд
	 * \param [in] resultStr - строка со знаком результата
	 * \return строка с результатом вычисления деления двух операндов
	 */
	string performDivision(LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr);

	/**
	 * \brief Выполнение операции возведения в степень, учитывая, при наличии, знаки операндов
	 * \param [in] firstOp - первый операнд
	 * \param [in] secondOp - второй операнд
	 * \param [in] resultStr - строка со знаком результата
	 * \return строка с результатом вычисления возведения операнда в степень (второй операнд)
	 */
	string performExponentiation(const LongFloatNumber& firstOp, const LongFloatNumber& secondOp, string resultStr);

	/**
	 * \brief Получить тип ошибки.
	 * \return Тип ошибки.
	 */
	ErrorType getErrorType() const;
	/**
	 * \brief Получить аттрибут выражения.
	 * \return Аттрибут ошибки.
	 */
	string getErrorAttribute() const;

	/**
	 * \brief Получить тип операции выражения.
	 *
	 * Метод предназначен для модульного тестирования и отладки работы класса Expression.
	 * Не является обязательной частью основной функциональности программы.
	 *
	 * \return Тип операции (enum ExpressionType).
	 */
	ExpressionType getTypeOper() const { return this->typeOper; }

	/**
	 * \brief Получить строковое значение первого операнда выражения.
	 *
	 * Используется для модульных тестов и проверки корректного парсинга выражения.
	 * Не обязателен для работы основной программы.
	 *
	 * \return Первый операнд в виде строки.
	 */
	string getFirstOperand() const { return this->firstOperand; }

	/**
	 * \brief Получить строковое значение второго операнда выражения.
	 *
	 * Предназначен для использования в модульных тестах и анализа работы конструктора Expression.
	 * Не входит в стандартный API класса.
	 *
	 * \return Второй операнд в виде строки.
	 */
	string getSecondOperand() const { return this->secondOperand; }

	/**
	 * \brief Получить значение точности (precision) для операций деления/возведения в степень.
	 *
	 * Используется для модульных тестов, проверки корректного чтения и хранения точности.
	 * Не является обязательной частью основной бизнес-логики.
	 *
	 * \return Значение точности (число знаков после запятой).
	 */
	int getPrecision() const { return this->precision; }

private:
	LongFloatNumber result;         // Результат вычисления
	ExpressionType typeOper;     ///< Тип операции
	string valOper;              ///< Оператор
	string firstOperand;         ///< Первый операнд
	string secondOperand;        ///< Второй операнд
	int precision = 0;           ///< Точность (для деления)
	bool isFirstOpNegative = false;   ///< Первый операнд отрицателен
	bool isSecondOpNegative = false;  ///< Второй операнд отрицателен

	ErrorType errorType;         ///< Тип ошибки
	string errorAttribute;       ///< Атрибут ошибки

	/// Словарь операторов
	map<string, ExpressionType> operation_dict{
		{"+", Addition},
		{"-", Subtraction},
		{"*", Multiplication},
		{"/", Division},
		{"^", Exponentiation}
	};
};

#endif // EXPRESSION_H