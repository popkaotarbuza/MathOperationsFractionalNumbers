#include "Error.h"
#include "LongFloatNumber.h"

#include <fstream>

string readTXTfile(const string& inputFilePath) {
    ifstream in;       
    in.open(inputFilePath); 
    string emptyStr = {};
  
    if (!in.is_open()) {
		Error error(InFileNotExist, inputFilePath);
        cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
        return emptyStr;
    }
	else
    {
        string inputStr;
        unsigned int countStr = 0;
        while (in >> inputStr) {
            if (countStr > 1) {
                Error error(MultipleLinesInFile, inputFilePath);
                cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
                return emptyStr;
            }
            countStr++;
        }

        LongFloatNumber expr(inputStr);
        expr.parseInputString(inputStr);
        return inputStr;
    }
}

void generateOutputTXTfile(const string& inputStr, const string& outputFilePath) {
    ofstream out;       
    out.open(outputFilePath);

    LongFloatNumber expr;
    string result = expr.pullExpr(inputStr);

    if (out.is_open())
    {
        out << "its output file" << endl;
    }
    else {
        Error error(OutFileCreateFail, outputFilePath);
        cout << error.getErrorMessage(error.errorType, error.errorAttribute) << endl;
    }
}

int main(int argc, char* argv[]) {
    string inputFilePath;
    string outputFilePath;

    cin >> inputFilePath;
    string inputStr = readTXTfile(inputFilePath);
    if (!inputStr.empty()) {
        cin >> outputFilePath;
        generateOutputTXTfile(inputStr, outputFilePath);
    }

    
	
}