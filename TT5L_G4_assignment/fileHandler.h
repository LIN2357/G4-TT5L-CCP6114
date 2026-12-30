#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class FileHandler
{
private:

    ifstream inputFile;

    ofstream outputFile;

public:

    bool openInput(string filename)
    {
        if (inputFile.is_open())
        {
            inputFile.close();
        }

        inputFile.clear();

        inputFile.open(filename.c_str());

        return inputFile.is_open();
    }

    bool openOutput(string filename)
    {
        if (outputFile.is_open())
        {
            outputFile.close();
        }

        outputFile.clear();

        outputFile.open(filename.c_str());

        return outputFile.is_open();
    }

    bool getLine(string &line)
    {
        return static_cast<bool>(getline(inputFile, line));
    }

    void writeLine(string text)
    {
        if (outputFile.is_open())
        {
            outputFile << text << endl;
        }
    }

    ofstream& getOutputFile()
    {
        return outputFile;
    }

    void closeFiles()
    {
        if (inputFile.is_open())
        {
            inputFile.close();
        }

        if (outputFile.is_open())
        {
            outputFile.close();
        }
    }
};

#endif
