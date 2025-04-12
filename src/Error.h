#ifndef ERROR_H
#define ERROR_H

#include <string>

using namespace std;

enum ErrorType {
    NoError,                 // Ошибок нет
    InFileNotExist,          // Входной файл не найден
    OutFileCreateFail,       // Выходной файл не получилось создать
    MultipleLinesInFile,     // Входной файл содержит более одной строки
    OnlyTwoOperands,         // В строке должно быть только два операнда
    OperandOutOfRange,       // Операнд выходит за пределы диапазона
    UnsupportedOperator,     // Неподдерживаемая операция
    InvalidOperand,          // Недопустимый операнд
    MissingExponentOperand   // Отсутствует операнд степени
};

struct Error {
public:
    Error(ErrorType errorType, const string& errorAttribute);

	ErrorType errorType;            // Тип ошибки
    string errorAttribute;       // Аттрибут ошибки

    // Метод получения текста сообщения об ошибке
    string getErrorMessage(ErrorType errorType, const string& errorAttribute);
};

#endif // ERROR_H