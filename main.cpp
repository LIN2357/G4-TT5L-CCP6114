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
    }
    inputFile.close();
    return 0;
}