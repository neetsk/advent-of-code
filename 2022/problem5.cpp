#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <stack>
#include <stdio.h>
#include <string.h>

using namespace std;

// using constructor of string s(char arr) cannot be used after its first creation
// must return and save to a temp string to make it useable
string convertToString(char* a) {
    string s(a);
    return s;
}

int main() {
    // Open input file
    ifstream file;
    file.open("input5.txt");
    if (!file.is_open()) {
        cout << "file not found";
        return 0;
    }

    string line;
    // Data structure for each of the stacks of boxes
    vector <stack<char>> stacks;
    // store the lines of boxes on each stack
    vector <string> data;

    while (!file.eof()) {
        getline(file, line);
        if (line[0] == ' ' && line[1] == '1') {
            // rewrite string data to char array for strtok use
            char* charArray = &line[0];
            char *ptr;
            // find first token (with token being " ")
            ptr = strtok(charArray, " ");
            // create a new stack for each column of stacks
            while(ptr != NULL) {
                stack<char> temp;
                stacks.push_back(temp);
                ptr = strtok(NULL, " ");
            }   
            // if the space is not blank in that row, add it to its appropriate stack
            for (int i = data.size() - 1; i >= 0; i--) {
                for (int j = 1; j < data[i].length(); j+=4) {
                    if (data[i][j] != ' ') {
                        // conversion from number of spaces in format to actual box data
                        // this would not work with box numbers like AA 
                        stacks[(j-1)/4].push(data[i][j]);
                    }
                }
            }
        } else if (line[0] == 'm') { // move line
            // convert string to char array to split by token
            char* charArray = &line[0];
            char *ptr;
            ptr = strtok(charArray, " ");

            // parse relevant data from tokens into these ints
            int numBoxes = 0;
            int from = 0;
            int to = 0;

            int i = 0;
            while(ptr != NULL) {
                // parse only based on relevant data
                string temp = convertToString(ptr);
                if (i == 1) {
                    numBoxes = stoi(temp);
                } else if (i == 3) {
                   from = stoi(temp);
                } else if (i == 5) {
                    to = stoi(temp);
                }
                i++;
                ptr = strtok(NULL, " ");
            }
            
            // Part 1
            /*
            char tempPop;
            for (int a = 0; a < numBoxes; a++) {
                tempPop = stacks[from - 1].top();
                stacks[from - 1].pop();
                stacks[to - 1].push(tempPop);
            }
            */

            // Part 2
            vector <char> removed;
            for (int a = 0; a < numBoxes; a++) {
                removed.push_back(stacks[from - 1].top());
                stacks[from - 1].pop();
            }
            for (int r = removed.size() - 1; r >= 0; r--) {
                stacks[to - 1].push(removed[r]);
            }

        } else {
            // line starts with a [ so we will add it to our stack data
            data.push_back(line);
        }
    }
    // print final answer
    for (int b = 0; b < stacks.size(); b++) {
        cout << stacks[b].top() << " ";
    }
}