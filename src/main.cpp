#include "Error.h"
#include "LongFloatNumber.h"
#include "Expression.h"

#include <fstream>

int readTXTfile(string& inputStr, const string& inputFilePath, ErrorType& errorType, string& errorAttribute) {
    ifstream in;       
    in.open(inputFilePath); 
  
    if (!in.is_open()) {
        errorType = InFileNotExist;
        errorAttribute = inputFilePath;

        in.close();
        return 1;
    }
    unsigned int countStr = 0;
    string line;

    while (getline(in, line)) {
        countStr++;
        if (countStr > 1) {
            errorType = MultipleLinesInFile;
            errorAttribute = inputFilePath;
            in.close();
        }
        inputStr = line;  
    }

    in.close();
    return 0;
}

int generateOutputTXTfile(const string& inputStr, const string& outputFilePath, ErrorType& errorType, string& errorAttribute) {
    ofstream out;       
    out.open(outputFilePath);

    if (!out.is_open()) {
        out.close();
        errorType = OutFileCreateFail;
        errorAttribute = outputFilePath;
        return 1;
    }
    else {
        Expression expr(inputStr);
        errorType = expr.getErrorType();
        errorAttribute = expr.getErrorAttribute();

        if (errorType != NoError) return 1;
        else out << expr.calculateExpr();
    }

    out.close();
    return 0;
}


int main(int argc, char* argv[]) {
    //if (argc != 3) {  // Ожидаем 3 аргумента (включая имя программы)
    //    cout << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
    //    return 1; // Завершаем программу с ошибкой, если аргументов недостаточно
    //}
    Error error;
    ErrorType errorType = NoError;
    string errorAttribute = "";

    string inputStr = "";

    string inputFilePath = argv[1];
    string outputFilePath = argv[2];

    cout << "ладада";

    // string inputFilePath = "input.txt";
	// string outputFilePath = "output.txt";

    if (readTXTfile(inputStr, inputFilePath, errorType, errorAttribute) || generateOutputTXTfile(inputStr, outputFilePath, errorType, errorAttribute)) {
        cout << error.getErrorMessage(errorType, errorAttribute) << endl;
        return 1;
    }

    return 0;
}