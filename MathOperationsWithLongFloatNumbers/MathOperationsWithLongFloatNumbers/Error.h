/**
 * \file Error.h
 * \brief Описание структуры и перечисления ошибок для обработки ошибок программы.
 */

#ifndef ERROR_H
#define ERROR_H

#include <string>

using namespace std;

/**
 * \enum ErrorType
 * \brief Коды ошибок, возникающих при работе с выражениями.
 */
enum ErrorType {
    NoError,                 		/// Ошибок нет
    InFileNotExist,          		/// Входной файл не найден
    OutFileCreateFail,       		/// Выходной файл не получилось создать
    MultipleLinesInFile,     		/// Входной файл содержит более одной строки
    OnlyTwoOperands,         		/// В строке должно быть только два операнда для всех операций кроме деления
    OnlyThreeOperands,              /// В строке должно быть только три операнда для операции деления
    OperandOutOfRange,       		/// Операнд не принадлежит указанному диапазону
    UnsupportedOperator,     		/// Неподдерживаемая операция
    InvalidExponentRange,           /// Показатель степени вне указанного диапазона
    InvalidPrecisionRange,          /// Количество знаков после запятой частного (точность деления) вне указанного диапазона
    DivisionByZero,                 /// Деление на ноль запрещено!
    ZeroExponentationByZero         /// 0^0 - это неопределленость!
};

/**
 * \struct Error
 * \brief Класс для хранения и получения сообщения об ошибке.
 */
struct Error {
public:
    /**
     * \brief Конструктор по умолчанию.
     */
    Error();

    /**
     * \brief Получить сообщение об ошибке по типу и атрибуту.
     * \param [in] errorType тип ошибки
     * \param [in] errorAttribute атрибут (дополнительная информация)
     * \return строка-сообщение
     */
    string getErrorMessage(ErrorType errorType, const string& errorAttribute);

private:
    ErrorType errorType;          ///< Тип ошибки
    string errorAttribute;        ///< Атрибут ошибки
};

#endif // ERROR_H