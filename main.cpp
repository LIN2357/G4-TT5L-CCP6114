// *********************************************************
// Program: YOUR_FILENAME.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT5L
// Trimester: 2630
// Member_1: 262UC2530B | Lim Shao Qi | LIM.SHAO.QI1@student.mmu.edu.my | 01115033731
// Member_2: 262UC25359 | Ethan Lim Hao Weng | ETHAN.LIM.HAO1@student.mmu.edu.my | 0122107353
// Member_3: 262UC2619Y | Goh Wei Hong | GOH.WEI.HONG2@student.mmu.edu.my | 0136572287
// Member_4: 261UC26053 | Abdullah Muhammad Hissan | ABDULLAH.MUHAMMAD.HISSAN@student.mmu.edu.my | 01169305620
// *********************************************************
// Task Distribution
// Member_1:Create markbook, create marksheet, insert, print
// Member_2:File handling, reading input, console output, writing output
// Member_3:Update, drop, LEN
// Member_4:Error Handling, Diagrams, Pseudocode, Testing, Documentation
// *********************************************************

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

#include "markbook.h"
#include "marksheet.h"
#include "fileHandler.h"

using namespace std;

class Interpreter
{
private:

    Markbook markbook;
    Marksheet marksheet;
    FileHandler fileHandler;

    string trim(string text)
    {
        while (!text.empty() &&
               isspace(static_cast<unsigned char>(text[0])))
        {
            text.erase(0, 1);
        }

        while (!text.empty() &&
               isspace(static_cast<unsigned char>(text[text.length() - 1])))
        {
            text.erase(text.length() - 1, 1);
        }

        return text;
    }

    // Display command.
    void showCommand(string command)
    {
        cout << "> " << command;

        if (command.empty() || command[command.length() - 1] != '\n')
        {
            cout << endl;
        }

        fileHandler.getOutputFile() << "> " << command;

        if (command.empty() || command[command.length() - 1] != '\n')
        {
            fileHandler.getOutputFile() << endl;
        }
    }

    // Split student values.
    vector<string> splitValues(string data)
    {
        vector<string> values;
        string value;
        bool insideQuotes = false;

        for (int i = 0; i < data.length(); i++)
        {
            char current = data[i];

            if (current == '"')
            {
                insideQuotes = !insideQuotes;
            }
            else if (current == ',' && !insideQuotes)
            {
                values.push_back(trim(value));
                value = "";
            }
            else
            {
                value += current;
            }
        }

        if (!value.empty())
        {
            values.push_back(trim(value));
        }

        return values;
    }

    // Create marksheet.
    void createMarksheet(string statement)
    {
        size_t nameStart = statement.find("CREATE MARKSHEET") + 16;

        size_t bracketPosition = statement.find('(', nameStart);

        if (bracketPosition == string::npos)
        {
            cout << "Error: Invalid CREATE MARKSHEET statement." << endl;
            return;
        }

        string name = trim(
            statement.substr(
                nameStart,
                bracketPosition - nameStart
            )
        );

        marksheet.setName(name);

        size_t position = bracketPosition + 1;

        vector<string> columnLines;

        while (position < statement.length())
        {
            size_t firstQuote = statement.find('"', position);

            if (firstQuote == string::npos)
                break;

            size_t secondQuote = statement.find('"', firstQuote + 1);

            if (secondQuote == string::npos)
                break;

            string columnName = statement.substr(
                firstQuote + 1,
                secondQuote - firstQuote - 1
            );

            size_t thirdQuote = statement.find('"', secondQuote + 1);

            if (thirdQuote == string::npos)
                break;

            size_t fourthQuote = statement.find('"', thirdQuote + 1);

            if (fourthQuote == string::npos)
                break;

            string columnType = statement.substr(
                thirdQuote + 1,
                fourthQuote - thirdQuote - 1
            );

            if (!marksheet.addColumn(columnName, columnType))
            {
                cout << "Error: Invalid column type or more than 10 columns."
                     << endl;
                return;
            }

            columnLines.push_back(
                "\"" + columnName + "\":\"" + columnType + "\","
            );

            position = fourthQuote + 1;
        }

        // Rebuild command with line breaks.
        string displayStatement;

        displayStatement = "CREATE MARKSHEET " + name + "({\n";

        for (int i = 0; i < columnLines.size(); i++)
        {
            displayStatement += columnLines[i] + "\n";
        }

        displayStatement += "});";

        showCommand(displayStatement);
    }

    // Insert student.
    void insertStudent(string statement)
    {
        size_t setPosition = statement.find("SET");

        if (setPosition == string::npos)
        {
            cout << "Error: Invalid INSERT statement." << endl;
            return;
        }

        size_t openBracket = statement.find('[', setPosition);

        size_t closeBracket = statement.find(']', openBracket);

        if (openBracket == string::npos ||
            closeBracket == string::npos)
        {
            cout << "Error: Invalid INSERT statement." << endl;
            return;
        }

        string data = statement.substr(
            openBracket + 1,
            closeBracket - openBracket - 1
        );

        vector<string> values = splitValues(data);

        if (marksheet.insertRow(values))
        {
            showCommand(statement);
        }
        else
        {
            cout << "Error: Student data does not match marksheet columns."
                 << endl;
        }
    }

    // Print marksheet.
    void printMarksheet(string statement)
    {
        showCommand(statement);

        marksheet.printToScreen();

        if (fileHandler.getOutputFile().is_open())
        {
            marksheet.writeCSV(fileHandler.getOutputFile());
        }
    }

    // Execute statement.
    void executeStatement(string statement, string inputFilename)
    {
        statement = trim(statement);

        // CREATE FILE
        if (statement.find("CREATE FILE") == 0)
        {
            size_t start = statement.find("CREATE FILE") + 11;

            size_t end = statement.find(';');

            if (end == string::npos)
            {
                cout << "Error: Invalid CREATE FILE statement." << endl;
                return;
            }

            string outputFilename = trim(
                statement.substr(start, end - start)
            );

            if (fileHandler.openOutput(outputFilename))
            {
                showCommand(statement);
            }
            else
            {
                cout << "Error: Cannot create output file." << endl;
            }
        }

        // MARKBOOKS
        else if (statement == "MARKBOOKS;")
        {
            showCommand(statement);

            cout << inputFilename << endl;

            fileHandler.writeLine(inputFilename);
        }

        // CREATE MARKSHEET
        else if (statement.find("CREATE MARKSHEET") == 0)
        {
            createMarksheet(statement);
        }

        // MARKSHEETS
        else if (statement == "MARKSHEETS;")
        {
            showCommand(statement);

            cout << marksheet.getName() << endl;

            fileHandler.writeLine(marksheet.getName());
        }

        // INSERT INTO
        else if (statement.find("INSERT INTO") == 0)
        {
            insertStudent(statement);
        }

        // PRINT
        else if (statement.find("PRINT") == 0)
        {
            printMarksheet(statement);
        }

        else
        {
            cout << "Error: Unknown statement: "
                 << statement << endl;
        }
    }

public:

    // Read input file and execute statements.
    void run(string inputFilename)
    {
        markbook.setName(inputFilename);

        if (!fileHandler.openInput(inputFilename))
        {
            cout << "Error: Cannot open input file." << endl;
            return;
        }

        string line;
        string statement = "";

        while (fileHandler.getLine(line))
        {
            line = trim(line);

            if (line.empty())
            {
                continue;
            }

            statement += line + "\n";

            if (line.find(';') != string::npos)
            {
                executeStatement(statement, markbook.getName());

                statement = "";
            }
        }

        fileHandler.closeFiles();
    }
};

// Main function.
int main()
{
    Interpreter interpreter;

    interpreter.run("fileInput.ms");

    cout << endl;

    return 0;
}
