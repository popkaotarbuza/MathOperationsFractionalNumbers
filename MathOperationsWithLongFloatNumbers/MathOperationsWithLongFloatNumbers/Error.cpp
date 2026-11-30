/**
 * \file Error.cpp
 * \brief Реализация структуры Error — обработка и генерация сообщений об ошибках.
 */

#include "Error.h"

Error::Error()
    : errorType(NoError), errorAttribute("") {
};

string Error::getErrorMessage(ErrorType errorType, const string& errorAttribute) {
    switch (errorType) {
    case ErrorType::NoError:
        return "Ошибок нет.";

    case ErrorType::InFileNotExist:
        return "Неверно указан файл с входными данными. Возможно, файл не существует.\nУказанный путь входного файла:\n'" + errorAttribute + "'.";

    case ErrorType::OutFileCreateFail:
        return "Неверно указан файл для выходных данных. Возможно, указанного расположения не существует или нет прав на запись.\nУказанный путь выходного файла:\n'" + errorAttribute + "'.";

    case ErrorType::MultipleLinesInFile:
        return "Программа принимает на вход файлы, содержащие только одну строку. Разместите каждую строку в отдельном файле.";

    case ErrorType::OnlyTwoOperands:
        return "На входе должно быть ровно два операнда для всех операций, кроме деления и возведения в отрицательную степень.";

    case ErrorType::OnlyThreeOperands:
        return "Для операций деления и возведения в отрицательную степень на входе должно быть ровно три операнда.";

    case ErrorType::OperandOutOfRange:
        return "Операнд '" + errorAttribute + "' не является дробным числом, в котором целая и дробная части — натуральные числа – разделяются точкой, а суммарное количество цифр числа должно быть не меньше 1 и не больше 200.";

    case ErrorType::UnsupportedOperator:
        return "Оператор '" + errorAttribute + "' не поддерживается. Для объявления оператора используйте следующие обозначения:\nОперация сложения - '+'\nОперация вычитания - '-'\nОперация умножения - '*'\nОперация деления - '/'\nОперация возведении в степень - '^'";

    case ErrorType::InvalidExponentRange:
        return "Показатель степени '" + errorAttribute + "' должен быть целым числом в диапазоне от -100 до 100.";

    case ErrorType::InvalidPrecisionRange:
        return "Количество знаков после запятой частного '" + errorAttribute + "' должно быть целым числом в диапазоне от 0 до 100.";

    case ErrorType::DivisionByZero:
        return "Деление на ноль запрещено!";
    case ErrorType::ZeroExponentationByZero:
        return "0^0 - это неопределенность!";
    default:
        return "Неизвестная ошибка.";
    }
}
