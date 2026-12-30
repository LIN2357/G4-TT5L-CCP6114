#ifndef MARKSHEET_H
#define MARKSHEET_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

// Store column information.
struct Column
{
    string name;
    string type;
};

// Store marksheet information.
class Marksheet
{
private:

    string marksheetName;

    vector<Column> columns;

    vector<vector<string>> rows;

public:

    Marksheet()
    {
        marksheetName = "";
    }

    // Set marksheet name.
    void setName(string name)
    {
        marksheetName = name;
    }

    // Get marksheet name.
    string getName()
    {
        return marksheetName;
    }

    // Add a column to marksheet.
    bool addColumn(string columnName, string columnType)
    {
        if (columnType != "str" && columnType != "int")
        {
            return false;
        }

        if (columns.size() >= 10)
        {
            return false;
        }

        Column newColumn;

        newColumn.name = columnName;
        newColumn.type = columnType;

        columns.push_back(newColumn);

        return true;
    }

    // Get number of columns.
    int getColumnCount()
    {
        return static_cast<int>(columns.size());
    }

    // Insert student data.
    bool insertRow(vector<string> values)
    {
        if (values.size() != columns.size())
        {
            return false;
        }

        // Check data types.
        for (int i = 0; i < values.size(); i++)
        {
            if (columns[i].type == "int")
            {
                if (values[i].empty())
                {
                    return false;
                }

                for (int j = 0; j < values[i].length(); j++)
                {
                    if (!isdigit(static_cast<unsigned char>(values[i][j])))
                    {
                        return false;
                    }
                }
            }
        }

        rows.push_back(values);

        return true;
    }

    // Display marksheet on screen.
    void printToScreen()
    {
        // Display column characters.
        cout << "-";

        for (int i = 0; i < getColumnCount(); i++)
        {
            cout << "," << static_cast<char>('A' + i);
        }

        cout << endl;

        // Display column names.
        cout << "0";

        for (int i = 0; i < getColumnCount(); i++)
        {
            cout << "," << columns[i].name;
        }

        cout << endl;

        // Display student records.
        for (int i = 0; i < rows.size(); i++)
        {
            cout << i + 1;

            for (int j = 0; j < rows[i].size(); j++)
            {
                cout << "," << rows[i][j];
            }

            cout << endl;
        }
    }

    // Write marksheet into CSV file.
    void writeCSV(ofstream &outputFile)
    {
        // Write column names.
        for (int i = 0; i < getColumnCount(); i++)
        {
            if (i > 0)
            {
                outputFile << ",";
            }

            outputFile << columns[i].name;
        }

        outputFile << endl;

        // Write student records.
        for (int i = 0; i < rows.size(); i++)
        {
            for (int j = 0; j < rows[i].size(); j++)
            {
                if (j > 0)
                {
                    outputFile << ",";
                }

                outputFile << rows[i][j];
            }

            outputFile << endl;
        }
    }
};

#endif
