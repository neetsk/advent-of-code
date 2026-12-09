#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

int x, y;
int curX, curY;

bool checkLineSight(int** grid, int i, int j, int height);

int main() {
    ifstream file;
    file.open("input8example.txt");
    //file.open("input8.txt");

    if (!file.is_open()) {
        cout << "file not found";
        return 0;
    }

    vector <string> lines;

    string line;
    while (!file.eof()) {
        getline(file, line);
        lines.push_back(line);
    }

    int totGrids = 0;
    int** grid = new int*[lines.size()];
    for(int i = 0; i < lines.size(); i++) {
        grid[i] = new int[lines[0].length()];
        for (int j = 0; j < lines[0].length(); j++) {
            totGrids++;
            grid[i][j] = int(lines[i][j]) - 48;
        }
        cout << endl;
    }

    x = lines.size();
    y = lines[0].size();

    int visible = 0;
    for (int i = 0; i < lines.size(); i++) {
        for (int j = 0; j < lines[0].size(); j++) {
            if (i == 0 || j == 0 || j == lines[0].size() - 1 || i == lines.size() - 1) {
                visible++;
            } else {
                curX = i;
                curY = j;
                if (checkLineSight(grid, i, j, grid[i][j])) {
                    visible++;
                }
            }
        }
    }

    cout << endl << "total grids: " << totGrids << endl;
    cout << "visible trees: " << visible << endl;
}

bool checkLineSight(int** grid, int i, int j, int height) {
    cout << i << " " << j << endl;
    bool ans = true;
    if (i == -1 || j == -1 || i == x || j == y) {
        return false;
    } 
    
    if (grid[i][j] >= height && curX != i && curY != y) {
        return true;
    } 

    ans = checkLineSight(grid, i - 1, j, height) ||
        checkLineSight(grid, i + 1, j, height) ||
        checkLineSight(grid, i, j + 1, height) ||
        checkLineSight(grid, i, j - 1, height);
    return ans;
}