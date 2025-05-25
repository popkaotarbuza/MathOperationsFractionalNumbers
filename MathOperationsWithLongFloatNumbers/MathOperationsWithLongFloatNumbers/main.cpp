#include "Error.h"
#include "LongFloatNumber.h"
#include "Expression.h"

#include <fstream>

// Чтение одной строки из текстового файла inputFilePath в inputStr.
// При ошибке записывает тип ошибки и атрибут, возвращает 1. При успехе — 0.
int readTXTfile(string& inputStr, const string& inputFilePath, ErrorType& errorType, string& errorAttribute) {
    ifstream in;
    in.open(inputFilePath);

    // Ошибка открытия файла
    if (!in.is_open()) {
        errorType = InFileNotExist;
        errorAttribute = inputFilePath;
        in.close();
        return 1;
    }

    unsigned int countStr = 0;
    string line;

    // Чтение файла построчно
    while (getline(in, line)) {
        countStr++;
        // Если строк больше одной — ошибка
        if (countStr > 1) {
            errorType = MultipleLinesInFile;
            errorAttribute = inputFilePath;
            in.close();
            return 1;
        }
        inputStr = line;
    }

    in.close();
    return 0;
}

// Генерирует текстовый файл по пути outputFilePath с результатом вычисления выражения из inputStr.
// В случае ошибки записывает тип ошибки и атрибут, возвращает 1. При успехе — 0.
int generateOutputTXTfile(const string& inputStr, const string& outputFilePath, ErrorType& errorType, string& errorAttribute) {
    Expression expr(inputStr); // Создание объекта для вычисления выражения
    errorType = expr.getErrorType();
    errorAttribute = expr.getErrorAttribute();

    // Если в выражении ошибка — выход
    if (errorType != NoError) {
        return 1;
    }
    ofstream out;
    out.open(outputFilePath);

    // Ошибка открытия файла для записи
    if (!out.is_open()) {
        out.close();
        errorType = OutFileCreateFail;
        errorAttribute = outputFilePath;
        return 1;
    }

    out << expr.calculateExpr(); // Запись результата вычисления

    out.close();
    return 0;
}


// Точка входа программы: читает выражение из входного файла и записывает результат в выходной файл.
// В случае ошибки выводит сообщение и возвращает 1, иначе — 0.
int main(int argc, char* argv[]) {
    Error error;
    ErrorType errorType = NoError;
    string errorAttribute = "";

    string inputStr = "";

    string inputFilePath = argv[1];      // Путь к входному файлу
    string outputFilePath = argv[2];     // Путь к выходному файлу

    // Если произошла ошибка при чтении или записи — выводим сообщение и выходим с кодом 1
    if (readTXTfile(inputStr, inputFilePath, errorType, errorAttribute) ||
        generateOutputTXTfile(inputStr, outputFilePath, errorType, errorAttribute)) {
        cout << error.getErrorMessage(errorType, errorAttribute) << endl;
        return 1;
    }

    return 0;
}