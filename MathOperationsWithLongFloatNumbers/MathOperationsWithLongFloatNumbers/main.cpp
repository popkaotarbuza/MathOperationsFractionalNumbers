 /**
  * \file main.cpp
  * \brief Данный файл содержит главную функцию программы для вычисления выражений с длинной арифметикой.
  *
  * \mainpage Документация для программы "Длинная арифметика: вычисление выражений"
  *
  * Программа предназначена для вычисления выражений с длинными дробными числами, поддерживает операции сложения, вычитания, умножения, деления (с точностью) и возведения в степень с использованием длинной арифметики.
  * Для функционирования программы необходима операционная система Windows 7 или выше.
  * Программа разработана на языке C++ с использованием стандартных библиотек C++ и может быть скомпилирована в любой современной среде разработки (Visual Studio, g++, Clang).
  *
  * Программа принимает два аргумента командной строки: имя входного файла и имя выходного файла в формате 'txt'.
  *
  * Пример команды запуска программы:
  * \code
  * ./MathOperationsWithLongFloatNumbers.exe ./input.txt ./output.txt
  * \endcode
  *
  * Входной файл должен содержать ОДНУ строку с выражением (например: "12.34 56.78 +"), результат записывается в выходной файл.
  *
  * \author Litvinov Pavel
  * \date June 2025
  * \version 1.0
  */


#include "Error.h"
#include "LongFloatNumber.h"
#include "Expression.h"
#include <clocale>

#include <fstream>

 /**
  * \brief Читает одну строку из текстового файла.
  * \param [in,out] inputStr строка для результата
  * \param [in,out] inputFilePath путь к файлу
  * \param [in,out] errorType тип ошибки 
  * \param [in,out] errorAttribute атрибут ошибки 
  * \return 0 — успех, 1 — ошибка
  */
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

/**
 * \brief Генерирует файл с результатом вычисления выражения.
 * \param [in,out] inputStr строка-выражение
 * \param [in,out] outputFilePath путь к выходному файлу
 * \param [in,out] errorType тип ошибки (выходной параметр)
 * \param [in,out] errorAttribute атрибут ошибки (выходной параметр)
 * \return 0 — успех, 1 — ошибка
 */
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


/*!
 * \brief Главная функция программы
 * \param [in] argc - количество переданных аргументов командной строки
 * \param [in] argv - аргументы командной строки
 * \param [in] argv[0] - аргумент запуска программы
 * \param [in] argv[1] - путь к входному файлу
 * \param [in] argv[2] - путь к выходному файлу
 * \return 0 - программа завершилась без ошибок
 * \return 1 - программа завершилась с ошибкой
 */
int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Rus");

    // Проверяем, передано ли достаточно аргументов
    if (argc < 3) {
        cout << "Ошибка: недостаточно аргументов командной строки." << endl;
        cout << "Использование: " << argv[0] << " <входной_файл> <выходной_файл>" << endl;
        return 1;
    }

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