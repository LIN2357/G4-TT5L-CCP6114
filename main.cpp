#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ifstream inputFile("fileInput.ms");
    if (!inputFile.is_open()) {
        cout << "Error: Cannot open fileInput.ms" << endl;
        return 1;
    }
    string line;
    string marksheetName;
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
        else if (line.find("CREATE MARKSHEET") != string::npos) {
            size_t start = line.find("CREATE MARKSHEET") + 16;
            size_t end = line.find("(", start);

            marksheetName = line.substr(start, end - start);
            size_t first = marksheetName.find_first_not_of(" ");
            if (first != string::npos) {
                marksheetName = marksheetName.substr(first);
            }

            cout << "Marksheet created: " << marksheetName << endl;
        }
    }
    inputFile.close();
    return 0;
}