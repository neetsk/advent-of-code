#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main() {
    ifstream file;
    file.open("input3.txt");
    if (!file.is_open()) {
        cout << "didn't find input3";
        return 0;
    }

    string line;
    int lineNum = 0;
    string list[] = {"","",""};
    int points = 0;

    while (!file.eof()) {
        getline(file, line);
        if (lineNum == 0) {
            list[0] = line;
        } else if (lineNum == 1) {
            list[1] = line;
        } else if (lineNum == 2) {
            list[2] = line;
        }
        lineNum++;

        cout << list[0] << " " << list[1] << " " << list[2] << endl;

        if (lineNum == 3) {
            for (int i = 0; i < list[0].size(); i++) {
                if (list[1].find(list[0][i]) != string::npos) {
                    if (list[2].find(list[0][i]) != string::npos) {
                        if (int(list[0][i]) - 96 > 0) {
                            points += (int(list[0][i]) - 96);
                        } else {
                            points += (int(list[0][i]) - 38);
                        }
                        break;
                    }
                }
            }
            
            lineNum = 0;
        }

        //cout << line << endl << first << " " << second << endl;
    }
    cout << points;
}