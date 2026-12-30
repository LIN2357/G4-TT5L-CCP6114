#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <fstream>
#include <string>

using namespace std;

// Handle input and output files.
class FileHandler
{
private:

    ifstream inputFile;

    ofstream outputFile;

public:

    // Open input file.
    bool openInput(string filename)
    {
        inputFile.open(filename.c_str());

        return inputFile.is_open();
    }

    // Open output file.
    bool openOutput(string filename)
    {
        outputFile.open(filename.c_str());

        return outputFile.is_open();
    }

    // Read one line from input file.
    bool getLine(string &line)
    {
        return static_cast<bool>(getline(inputFile, line));
    }

    // Write information into output file.
    void writeLine(string text)
    {
        if (outputFile.is_open())
        {
            outputFile << text << endl;
        }
    }

    // Return output file.
    ofstream& getOutputFile()
    {
        return outputFile;
    }

    // Close files.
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
