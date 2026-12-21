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
        cout << line << endl;
    }
    inputFile.close();
    return 0;
}