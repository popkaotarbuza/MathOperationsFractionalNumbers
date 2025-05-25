#ifndef ERROR_H
#define ERROR_H

#include <string>

using namespace std;

enum ErrorType {
    NoError,                 		// Ошибок нет
    InFileNotExist,          		// Входной файл не найден
    OutFileCreateFail,       		// Выходной файл не получилось создать
    MultipleLinesInFile,     		// Входной файл содержит более одной строки
    OnlyTwoOperands,         		// В строке должно быть только два операнда для всех операций кроме деления
    OnlyThreeOperands,              // В строке должно быть только три операнда для операции деления
    OperandOutOfRange,       		// Операнд не принадлежит указанному диапазону
    UnsupportedOperator,     		// Неподдерживаемая операция
    InvalidExponentRange,           // Показатель степени вне указанного диапазона
    InvalidPrecisionRange,          // Количество знаков после запятой частного (точность деления) вне указанного диапазона
    DivisionByZero                  // Деление на ноль запрещено!
};

struct Error {
public:
    Error();

    // Метод получения текста сообщения об ошибке
    string getErrorMessage(ErrorType errorType, const string& errorAttribute);

private:
    ErrorType errorType;         	// Тип ошибки
    string errorAttribute;      	// Аттрибут ошибки
};

#endif // ERROR_H