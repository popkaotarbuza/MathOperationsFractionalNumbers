#include "Error.h"
Error::Error(ErrorType errorType, const string& errorAttribute) 
    : errorType(errorType), errorAttribute(errorAttribute) {}

string Error::getErrorMessage(ErrorType errorType, const string& errorAttribute) {
    switch (errorType) {
    case ErrorType::NoError:
        return "No errors.";
    case ErrorType::InFileNotExist:
        return "The input file is incorrectly specified. The file may not exist.\nSpecified input file path:\n'" + errorAttribute + "'.";
    case ErrorType::OutFileCreateFail:
        return "The output file is incorrectly specified. The specified location may not exist or there may be no write permissions.\nSpecified output file path:\n'" + errorAttribute + "'.";
    case ErrorType::MultipleLinesInFile:
        return "The program accepts input files with a single line. Place each line in a separate file.";
    case ErrorType::OnlyTwoOperands:
        return "There must be exactly two operands in the input.";
    case ErrorType::OperandOutOfRange:
        return "Operand " + errorAttribute + " is not a natural number with no more than 200 digits.";
    case ErrorType::UnsupportedOperator:
        return "Unrecognized operator " + errorAttribute + " .";
    case ErrorType::InvalidOperand:
        return "Unrecognized operand " + errorAttribute + " .";
    case ErrorType::MissingExponentOperand:
        return "There must be exactly two operands in the input.";
    default:
        return "Unknown error.";
    }

    /*switch (errorType) {
        case ErrorType::NoError:
            return "Ошибок нет.";
        case ErrorType::InFileNotExist:
            return "Неверно указан файл с входными данными. Возможно, файл не существует.\nУказанный путь входного файла:\n'" + errorAttribute + "'.";
        case ErrorType::OutFileNotExist:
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
    }*/
}