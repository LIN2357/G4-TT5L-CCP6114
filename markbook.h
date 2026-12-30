#ifndef MARKBOOK_H
#define MARKBOOK_H

#include <string>
using namespace std;

// Store the markbook information.
class Markbook
{
private:
    string inputFileName;

public:

    Markbook()
    {
        inputFileName = "";
    }

    void setName(string filename)
    {
        inputFileName = filename;
    }

    string getName()
    {
        return inputFileName;
    }
};

#endif
