#include "Error.h"
Error::Error(ErrorType errorType, const string& errorAttribute) 
    : errorType(errorType), errorAttribute(errorAttribute) {}

string Error::getErrorMessage(ErrorType errorType, const string& errorAttribute) {
    switch (errorType) {
        case ErrorType::NoError:
            return "Ошибок нет.";
        case ErrorType::InFileNotExist:
            return "Неверно указан файл с входными данными. Возможно, файл не существует.\nУказанный путь входного файла:\n'" + errorAttribute + "'.";
        case ErrorType::OutFileCreateFail:
            return "Неверно указан файл для выходных данных. Возможно указанного расположения не существует или нет прав на запись.\nУказанный путь выходного файла:\n'" + errorAttribute + "'.";
        case ErrorType::MultipleLinesInFile:
            return "Программа принимает на вход файлы из одной строки. Разместите каждую строчку в отдельном файле.";
        case ErrorType::OnlyTwoOperands:
            return "На входе должны быть ровно два операнда.";
        case ErrorType::OperandOutOfRange:
            return "Операнд " + errorAttribute + " не натуральное число, в котором не более 200 цифр.";
        case ErrorType::UnsupportedOperator:
            return "Не опознан оператор " + errorAttribute + " .";
        case ErrorType::InvalidOperand:
            return "Не опознан операнд " + errorAttribute + " .";
        case ErrorType::MissingExponentOperand:
            return "На входе должны быть ровно два операнда.";
        default:
            return "Неизвестная ошибка.";  
    }
}