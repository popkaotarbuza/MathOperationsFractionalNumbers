#include "Error.h"
#include "LongFloatNumber.h"
#include "Expression.h"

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
            Error error(MultipleLinesInFile, inputFilePath);
            cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
            inputStr = {};  
            break;
        }
        inputStr = line;  
    }

    in.close();
}

void generateOutputTXTfile(const string& inputStr, const string& outputFilePath) {
    ofstream out;       
    out.open(outputFilePath);

    if (!out.is_open()) {
        Error error(OutFileCreateFail, outputFilePath);
        cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
    }
    else {
        Expression expr(inputStr);
        out << expr.calculateExpr();
    }

    out.close();
}


int main(int argc, char* argv[]) {
    //if (argc != 3) {  // Ожидаем 3 аргумента (включая имя программы)
    //    cout << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
    //    return 1; // Завершаем программу с ошибкой, если аргументов недостаточно
    //}

    string inputStr;

    string inputFilePath = argv[1];
    string outputFilePath = argv[2];

    // string inputFilePath = "input.txt";
	// string outputFilePath = "output.txt";

    readTXTfile(inputStr, inputFilePath);

    if (!inputStr.empty()) {
        generateOutputTXTfile(inputStr, outputFilePath);
    }
}