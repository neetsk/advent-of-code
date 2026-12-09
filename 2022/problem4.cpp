#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    ifstream file;
    file.open("input4.txt");

    if (!file.is_open()) {
        cout << "File not found";
        return 0;
    }

    string line;
    int pairs = 0;
    while (!file.eof()) {
        getline(file, line);
        int a = line.find(",");
        string elf1 = line.substr(0, a);
        string elf2 = line.substr(a + 1);

        a = elf1.find("-");
        int elf1num1 = stoi(elf1.substr(0, a));
        int elf1num2 = stoi(elf1.substr(a + 1));
        a = elf2.find("-");
        int elf2num1 = stoi(elf2.substr(0, a));
        int elf2num2 = stoi(elf2.substr(a + 1));

        /*if (elf2num2 >= elf1num2 && elf2num1 <= elf1num1 ||
            elf2num2 <= elf1num2 && elf2num1 >= elf1num1) {
            pairs++;
        }*/

        if (!((elf2num1 > elf1num2 && elf2num2 > elf1num2) || (elf1num1 > elf2num1 && elf1num1 > elf2num2))) {
            pairs++;
            cout << "-  ";
        }

        cout << elf1 << " " << elf2 << endl;
    }
    cout << pairs;
}