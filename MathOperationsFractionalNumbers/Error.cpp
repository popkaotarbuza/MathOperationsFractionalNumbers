#include "Error.h"
//Error::Error() {
//    ErrorType errorType;
//	errorType = ErrorType::NoError;
//}

string Error::getErrorMessage(ErrorType errorType, const string& errorAttribute) {
    switch (errorType) {
        case ErrorType::NoError:
            return "Ошибок нет.";
        case ErrorType::InFileNotExist:
            return "Неверно указан файл с входными данными. Возможно, файл не существует. Указанный путь входного файла: " + errorAttribute + " .";
        case ErrorType::OutFileNotExist:
            return "Неверно указан файл для выходных данных. Возможно указанного расположения не существует или нет прав на запись. Указанный путь выходного файла: " + errorAttribute + " .";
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