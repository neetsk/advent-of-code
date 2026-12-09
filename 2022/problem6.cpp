#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main() {
    ifstream file;
    //file.open("input6example.txt");
    file.open("input6.txt");
    if (!file.is_open()) {
        cout << "file not found";
        return 0;
    }

    string line;
    // the number of unique characters required per packet
    const int uniqueChar = 4;
    // the number of unique characters required per message
    const int uniqueMessage = 14;
    while (!file.eof()) {
        getline(file, line);
        // Part 1
        /*
        if (line.size() < uniqueChar) {
            cout << "not enough chars compared to uniqueChar size" << endl;
        } else if (uniqueChar == 1) {
            cout << "uniqueChar is 1" << endl;
        } else {
            // flag to mark this window of uniqueChar characters contains a duplicate
            bool flag;
            // scan all sets of windows equal to the uniqueChar size
            for (int i = 0; i < line.size() - uniqueChar; i++) {
                flag = false;
                // start from the beginning of the window and check all pairs of characters
                for (int j = i; j < i + uniqueChar; j++) {
                    for (int k = j + 1; k < i + uniqueChar; k++) {
                        if (line[j] == line[k]) {
                            flag = true;
                        }
                    }
                }
                // we didn't find a duplicate so we have our answer
                if (!flag) {
                    cout << i + uniqueChar << endl;
                    break;
                }
            }
            // no answer found
            if (flag) {
                cout << -1 << endl;
            }
        } */

        // Part 2
        if (line.size() < uniqueMessage) {
            cout << "not enough chars compared to uniqueMessage size" << endl;
        } else if (uniqueMessage == 1) {
            cout << "uniqueMessage is 1" << endl;
        } else {
            bool flag;
            for (int i = 0; i < line.size() - uniqueMessage; i++) {
                flag = false;
                for (int j = i; j < i + uniqueMessage; j++) {
                    for (int k = j + 1; k < i + uniqueMessage; k++) {
                        if (line[j] == line[k]) {
                            flag = true;
                        }
                    }
                }
                if (!flag) {
                    cout << i + uniqueMessage << endl;
                    break;
                }
            }
            if (flag) {
                cout << -1 << endl;
            }
        }
    }
}

