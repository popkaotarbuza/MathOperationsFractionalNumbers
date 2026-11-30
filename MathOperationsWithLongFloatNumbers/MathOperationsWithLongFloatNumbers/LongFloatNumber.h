/**
 * \file LongFloatNumber.h
 * \brief Класс LongFloatNumber для работы с длинной арифметикой с фиксированной точностью.
 */

#ifndef LONGFLOATNUMBER_H
#define LONGFLOATNUMBER_H

#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

/**
 * \class LongFloatNumber
 * \brief Представляет длинное число с плавающей точкой и поддерживает основные арифметические операции.
 */
class LongFloatNumber {
public:
    /**
     * \brief Конструктор по умолчанию.
     */
    LongFloatNumber() {};

    /**
     * \brief Конструктор, преобразует строку-операнд в векторы целой и дробной части.
     * \param [in] inputOperand строка вида "123.45"
     */
    explicit LongFloatNumber(const string& inputOperand);  

    /**
     * \brief Вспомогательная функция для заполнения вектора цифрами из подстроки.
     * \param [in] str - исходная строка, содержащая число.
     * \param [in] from - начальная позиция (включительно) подстроки для обработки.
     * \param [in] to - конечная позиция (не включительно) подстроки для обработки.
     * \param [out] vec - вектор, в который будут помещены найденные цифры.
     */
    void fillDigits(vector<int>& vec, const string& str, int from, int to);

    /**
     * \brief Сложение двух длинных чисел.
     * \param [in] addends второе слагаемое
     * \return результат сложения
     */
    LongFloatNumber operator+(const LongFloatNumber& addends) const;

    /**
     * \brief Вычитание двух длинных чисел.
     * \param [in] subtrahend вычитаемое
     * \return результат вычитания
     */
    LongFloatNumber operator-(const LongFloatNumber& subtrahend) const;

    /**
     * \brief Умножение двух длинных чисел.
     * \param [in] factors второй множитель
     * \return результат умножения
     */
    LongFloatNumber operator*(const LongFloatNumber& factors) const;

    /**
     * \brief Деление двух длинных чисел с заданной точностью.
     * \param [in] divisor делитель
     * \return результат деления
     */
    LongFloatNumber operator/(const LongFloatNumber& divisor) const;

    /**
     * \brief Удаление ведущих нулей  из вектора цифр.
     * \param [in,out] num - вектор цифр, из которого необходимо удалить ведущие нули.
     */
    void removeLeadingZeros(vector<int>& num) const;

    /**
     * \brief Сравнение двух чисел в виде векторов цифр на больше или равно.
     * \param [in] firstNum - первый вектор цифр (сравниваемое число).
     * \param [in] secondNum - второй вектор цифр (с чем сравниваем).
     * \return true, если первое число больше или равно второму; false в противном случае.
     */
    bool isGreaterOrEqual(const vector<int>& firstNum, const vector<int>& secondNum) const;

    /**
     * \brief Возведение в степень (целый показатель).
     * \param [in] exponent показатель степени
     * \return результат возведения в степень
     */
    LongFloatNumber operator^(const LongFloatNumber& exponent) const;

    /**
     * \brief Оператор присваивания.
     */
    LongFloatNumber& operator=(const LongFloatNumber& other);

    /**
     * \brief Преобразует число к строковому виду (пример: "123.45").
     * \param [in] input объект LongFloatNumber для преобразования
     * \return строковое представление
     */
    string vectorToString(const LongFloatNumber& input) const;

    /**
     * \brief Установить точность для операций с плавающей точкой.
     * \param [in] precision число знаков после запятой
     */
    void setPrecision(const int& precision);

    /**
     * \brief Получить строковое представление текущего значения.
     */
    string getResult() const;

    /**
     * \brief Получить вектор целой части числа.
     *
     * Используется для модульных тестов и проверки внутреннего состояния объекта LongFloatNumber.
     * Не является обязательной частью основной функциональности класса.
     *
     * \return Вектор цифр, представляющий целую часть числа.
     */
    vector<int> getIntPart() const {
        return this->IntPart;
    }
    /**
     * \brief Получить вектор дробной части числа.
     *
     * Используется исключительно для модульных тестов и отладки.
     * Не обязателен для работы основной программы.
     *
     * \return Вектор цифр, представляющий дробную часть числа.
     */
    vector<int> getFractPart() const {
        return this->FractPart;
    }

    /**
     * \brief Установить вектор целой части числа.
     *
     * Предназначен для использования в модульных тестах и тестировании внутренних алгоритмов класса.
     * Не является частью стандартного API для пользователя класса.
     *
     * \param [in] IntPart Новый вектор цифр для целой части.
     */
    void setIntPart(const vector<int>& IntPart) {
        this->IntPart = IntPart;
    }

    /**
     * \brief Установить вектор дробной части числа.
     *
     * Используется для целей тестирования и проверки корректности работы класса LongFloatNumber.
     * Не предназначен для основного применения в программе.
     *
     * \param [in] FractPart Новый вектор цифр для дробной части.
     */
    void setFractPart(const vector<int>& FractPart) {
        this->FractPart = FractPart;
    }


private:
    string resultStr;          ///< Строковое представление числа
    int precision = 0;         ///< Точность (число знаков после запятой)
    vector<int> FractPart;     ///< Дробная часть
    vector<int> IntPart;       ///< Целая часть
};

#endif // LONGFLOATNUMBER_H