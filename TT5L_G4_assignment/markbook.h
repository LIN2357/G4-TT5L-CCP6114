#ifndef MARKBOOK_H
#define MARKBOOK_H

#include <string>

using namespace std;

class Markbook
{
private:

    string markbookName;

public:

    // Set markbook name.
    void setName(string name)
    {
        markbookName = name;
    }

    // Get markbook name.
    string getName()
    {
        return markbookName;
    }
};

#endif
