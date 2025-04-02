#include "Error.h"
#include "LongFloatNumber.h"

#include <fstream>

bool readTXTfile(const string inputFilePath) {
    //string inStr;
    ifstream in;       // поток для чтения
    in.open(inputFilePath); // окрываем файл для чтения
  
    if (!in.is_open()) {
        Error::getErrorMessage(InFileNotExist, inputFilePath);
        return false;
    }
	else
    {
        vector<int> parts();
		while (!in.eof())
		{
			string str;
			in >> str;
			cout << str << endl;
		}
        return true;
    }
}

void generateOutputTXTfile(const string outputFilePath) {
    ofstream out;       // поток для чтения
    out.open(outputFilePath); // окрываем файл для чтения

    if (out.is_open())
    {
        out << "its output file" << endl;
    }
    else Error::getErrorMessage(OutFileNotExist, outputFilePath);
}

int main(int argc, char* argv[]) {
    string inputFilePath;
    string outputFilePath;

    cin >> inputFilePath;

    if (readTXTfile(inputFilePath)) {
        return 0;
    }

    cin >> outputFilePath;
	generateOutputTXTfile(outputFilePath);
}