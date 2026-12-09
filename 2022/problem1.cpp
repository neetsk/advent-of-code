#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ifstream file;
    file.open("input1.txt");
    if (!file.is_open()) {
        cout << "file not open";
        return 0;
    }

    string line;
    bool flag = false;
    vector <int> calsPerElf;
    while(!file.eof()) {
        getline(file, line);
        if (!flag) {
            calsPerElf.push_back(stoi(line));
            flag = true;
        } else if (line != "") {
            calsPerElf.back() += stoi(line);
        } else {
            flag = false;
        }
    }

    sort(calsPerElf.begin(), calsPerElf.end());
    cout << calsPerElf.back() << endl;
    cout << calsPerElf.back() + calsPerElf[calsPerElf.size() - 2] + calsPerElf[calsPerElf.size() - 3];


    file.close();
}