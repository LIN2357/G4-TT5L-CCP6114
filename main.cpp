#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

int main() {
    ifstream inputFile("fileInput.ms");
    if (!inputFile.is_open()) {
        cout << "Error: Cannot open fileInput.ms" << endl;
        return 1;
    }

    string line;
    bool readingColumns = false;
    string marksheetName;
    vector<string> columnNames;
    vector<string> columnTypes;
    vector<vector<string>> studentData;

    while (getline(inputFile, line)) {

        if (line.find("CREATE FILE") == 0) {
            string fileName = line.substr(12);
            fileName.erase(fileName.find(";"));
            ofstream outputFile(fileName);

            if (outputFile.is_open()) {
                cout << "File created successfully: " << fileName << endl;
                outputFile.close();
            }

            else {
                cout << "Error: Cannot create file." << endl;
            }

        }

        else if (line.find("MARKBOOKS;") != string::npos) {
            cout << "Markbooks:" << endl;
        }

        else if (line.find("MARKSHEETS;") != string::npos) {
            cout << "Marksheets:" << endl;
            cout << marksheetName << endl;
        }

        else if (line.find("INSERT INTO") != string::npos) {
            size_t start = line.find("[");
            size_t end = line.find("]");

            if (start != string::npos && end != string::npos) {
                // Extract the data inside [ ]
                string valuesText = line.substr(start + 1, end - start - 1);
                stringstream ss(valuesText);
                string value;
                vector<string> student;

                while (getline(ss, value, ',')) {

                    size_t first = value.find_first_not_of(" ");
                    size_t last = value.find_last_not_of(" ");

                    if (first != string::npos) {
                        value = value.substr(first, last - first + 1);
                    }

                    if (value.front() == '"' && value.back() == '"') {
                        value = value.substr(1, value.length() - 2);
                    }

                    student.push_back(value);
                }

                studentData.push_back(student);
            }
        }

        else if (line.find("PRINT") != string::npos) {
            cout << "\nMarksheet: " << marksheetName << endl;
            cout << "-";
            for (int i = 0; i < columnNames.size(); i++) {
                cout << "," << char('A' + i);
            }
            cout << endl;
            cout << "0";
            for (int i = 0; i < columnNames.size(); i++) {
                cout << "," << columnNames[i];
            }
            cout << endl;
            for (int i = 0; i < studentData.size(); i++) {
                cout << i + 1;
                for (int j = 0; j < studentData[i].size(); j++) {
                    cout << "," << studentData[i][j];
                }
                cout << endl;
            }
        }

        else if (line.find("CREATE MARKSHEET") != string::npos) {
            string command = "CREATE MARKSHEET";
            size_t start = line.find(command) + command.length();
            size_t end = line.find("(", start);
            marksheetName = line.substr(start, end - start);
            size_t first = marksheetName.find_first_not_of(" ");

            if (first != string::npos) {
                marksheetName = marksheetName.substr(first);
            }

            cout << "Marksheet created: " << marksheetName << endl;
            readingColumns = true;

        }

        if (readingColumns) {

            if (line.find("});") != string::npos) {
                readingColumns = false;
            }

            else {
                size_t firstQuote = line.find('"');
                size_t secondQuote = line.find('"', firstQuote + 1);

                size_t thirdQuote = line.find('"', secondQuote + 1);
                size_t fourthQuote = line.find('"', thirdQuote + 1);

                if (firstQuote != string::npos &&
                    secondQuote != string::npos &&
                    thirdQuote != string::npos &&
                    fourthQuote != string::npos) {
                    string columnName = line.substr(firstQuote + 1,
                                                    secondQuote - firstQuote - 1);
                    string columnType = line.substr(thirdQuote + 1,
                                                    fourthQuote - thirdQuote - 1);
                    columnNames.push_back(columnName);
                    columnTypes.push_back(columnType);
                }

            }

        }

    }

    cout << "\nMarksheet Columns:" << endl;

    for (int i = 0; i < columnNames.size(); i++) {
        cout << columnNames[i] << " | "
            << columnTypes[i] << endl;
    }
    
    cout << "\nStudent Records:" << endl;

    for (int i = 0; i < studentData.size(); i++) {
        for (int j = 0; j < studentData[i].size(); j++) {
            cout << studentData[i][j] << " | ";
        }
        cout << endl;
    }
    inputFile.close();
    return 0;
}