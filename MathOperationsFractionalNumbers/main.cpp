#include "Error.h"
#include "LongFloatNumber.h"

#include <fstream>

void readTXTfile(string& inputStr, const string& inputFilePath) {
    ifstream in;       
    in.open(inputFilePath); 
  
    if (!in.is_open()) {
		Error error(InFileNotExist, inputFilePath);
        cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
        inputStr = {};
        return;
    }
    unsigned int countStr = 0;
    string line;

    while (getline(in, line)) {
        countStr++;

        if (countStr > 1) {
            // Если строк больше одной, сообщаем об ошибке
            Error error(MultipleLinesInFile, inputFilePath);
            cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
            inputStr = {};  // Очистить inputStr
            break;
        }

        inputStr = line;  // Сохраняем строку в inputStr
    }
}

void generateOutputTXTfile(const string& inputStr, const string& outputFilePath) {
    ofstream out;       
    out.open(outputFilePath);

    if (!out.is_open())
    {
        Error error(OutFileCreateFail, outputFilePath);
        cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
    }
    else {
        LongFloatNumber expr(inputStr);
        
        out << expr.resultExpr(inputStr);  // Выводим результат операции
    }
}

int main(int argc, char* argv[]) {
    string inputStr;

    string inputFilePath;
    string outputFilePath;

    //cin >> inputFilePath;
    readTXTfile(inputStr, "input_multiplication.txt");

    if (!inputStr.empty()) {
        //cin >> outputFilePath;
        generateOutputTXTfile(inputStr, "output.txt");
    }
}