#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    ifstream file;

    file.open("input2.txt");

    if(!file.is_open()) {
        cout << "file not open";
        return 0;
    }

    string line;
    int points = 0;
    while(!file.eof()) {
        getline(file, line);
        cout << line[0] << " " << line[2];

        if (line[2] == 'X') {
            if (line[0] == 'A') {
                points += 3;
            } else if (line[0] == 'B') {
                points += 1;
            } else if (line[0] == 'C') {
                points += 2;
            }
        } else if (line[2] == 'Y') {
            points += 3;
            if (line[0] == 'A') {
                points += 1;
            } else if (line[0] == 'B') {
                points += 2;
            } else if (line[0] == 'C') {
                points += 3;
            }
        } else if (line[2] == 'Z') {
            points += 6;
            if (line[0] == 'A') {
                points += 2;
            } else if (line[0] == 'B') {
                points += 3;
            } else if (line[0] == 'C') {
                points += 1;
            }
        }
    } 

    cout << points;
}  