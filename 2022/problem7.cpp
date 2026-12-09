#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdio.h>
#include <string.h>

using namespace std;

struct progFiles {
    string fileName; // name of file with extension
    int size; // size of file in bytes
};

struct node { // data structure to represent the memory space
    string dir; // directory name
    vector <progFiles> dirFiles; // files contained in directory
    vector <node> subDir;
    node* parent;

    node() {
        dir = "NULLDIR";
    }
};

node nullNode = node();

static const int TOTAL_SPACE = 70000000;
static const int UPDATE_SPACE = 30000000;

void findOneAbove(node* a, node root);

int sumDirectories(node root);

int usedSpace;
int freeSpace;
vector <int> directorySizes;
vector <string> directories;

string convertToString(char* a) {
    string s(a);
    return s;
}

int main() {
    ifstream file;
    //file.open("input7example.txt");
    file.open("input7.txt");

    if (!file.is_open()) {
        cout << "file not found";
        return 0;
    }

    node root;
    root.dir = "/";
    
    node* current = &root; // we assume the first line is $ cd /
    // so we will start at the root directory

    string line;
    while (!file.eof()) {
        getline(file, line);
        cout << line << endl;

        char* arr = &line[0];
        char* ptr;
        ptr = strtok(arr, " ");

        bool insideDollar = false;
        bool insideList = false;
        bool insideFile = false;
        bool insideCD = false;

        int tempBytes = 0;
        string tempFileName = "";

        while (ptr != NULL) {
            string temp = convertToString(ptr);
            if (temp == "$" || insideDollar) {
                insideDollar = true;
                // we are inside a user typed command
                if (temp == "cd" || insideCD) { // cd command
                    insideCD = true;
                    if (temp == "/") { // go back to root
                        current = &root;
                        insideCD = false;
                        insideDollar = false;
                    } else if (temp == "..") { // find one above the current dir
                        //findOneAbove(current, root);
                        current = current->parent;
                        /*
                        if (current == &nullNode) {
                            cout << "error in findOneAbove";
                            return 0;
                        }
                        */
                        insideCD = false;
                        insideDollar = false;
                    } else if (temp != "cd") { // move to a current directory one down
                        // find this current directory and move to it
                        // currentDIR = THIS ANSWER
                        bool foundSubDir = false;
                        for (int i = 0; i < current->subDir.size(); i++) {
                            if (current->subDir[i].dir == temp) {
                                current = &(current->subDir[i]);
                                foundSubDir = true;
                                break;
                            }
                        }
                        if (!foundSubDir) {
                            node newDir;
                            newDir.dir = temp;
                            newDir.parent = current;
                            //updateRoot(newDir, current, root);
                            current->subDir.push_back(newDir);
                            current = &(current->subDir.back());
                        }
                        insideCD = false;
                        insideDollar = false;
                    } 
                } else if (temp == "ls") {
                    // list all files in this dir
                    // we don't do anything in this function
                    // and will update our data structure in the next lines
                }
            } else {
                // we are inside a list command and therefore are updating our
                // understanding of the memory space
                if (temp == "dir" || insideList) { // we are listing a directory
                    if (insideList) {
                        temp = convertToString(ptr);
                        bool foundDir = false;
                        for (int i = 0; i < current->subDir.size(); i++) {
                            if (temp == current->subDir[i].dir) {
                                // found our value
                                foundDir = true;
                                break;
                            }
                        }
                        if (!foundDir) {
                            // FIX //

                            // FIX // 
                            node newDir;
                            newDir.dir = temp;
                            newDir.parent = current;
                            //updateRoot(newDir, current, root);
                            current->subDir.push_back(newDir);
                        }
                        insideList = false;
                    } else {
                        insideList = true;
                    }
                } else { // we are given a byte number to a file in this directory
                    if (insideFile) {
                        bool foundFile = false;
                        for (int i = 0; i < current->dirFiles.size(); i++) {
                            if (temp == current->dirFiles[i].fileName) {
                                current->dirFiles[i].size = tempBytes;
                                foundFile = true;
                                break;
                            }
                        }
                        if (!foundFile) {
                            // FIX //

                            // FIX // 
                            progFiles newFile;
                            newFile.fileName = temp;
                            newFile.size = tempBytes;
                            //updateRoot(newFile, current, root);
                            current->dirFiles.push_back(newFile);
                        }
                        insideFile = false;
                    } else {
                        tempBytes = stoi(temp);
                        insideFile = true;
                    }
                }
            }
            ptr = strtok(NULL, " ");
        }
    }

    // find answer to all dir less than 100k (part 1)
    sumDirectories(root);
    cout << endl << "Directories" << endl;
    for (int i = 0; i < directories.size(); i++) {
        cout << directories[i] <<  " " << directorySizes[i] << endl;
    }


    int finalPart1Total = 0;
    for (int i = 0; i < directorySizes.size(); i++) {
        if (directorySizes[i] < 100000) {
            finalPart1Total += directorySizes[i];
        }
        if (directories[i] == "/") {
            freeSpace = TOTAL_SPACE - directorySizes[i];
            usedSpace = TOTAL_SPACE - freeSpace;
        }
    }
    cout << endl << "Used Space: " << usedSpace << endl;
    cout << "Free Space: " << freeSpace << endl;
    cout << "Final total Part 1: " << finalPart1Total << endl;

    // find the directories to delete for part 2
    int smallestDiff = TOTAL_SPACE;
    int smallestDir = 0;
    string smallestDiffDir = "";
    for (int i = 0; i < directorySizes.size(); i++) {
        if (freeSpace + directorySizes[i] >= UPDATE_SPACE) {
            cout << directories[i] << " " << freeSpace + directorySizes[i] << endl;
            if (smallestDiff > freeSpace + directorySizes[i]) {
                smallestDiff = freeSpace + directorySizes[i];
                smallestDiffDir = directories[i];
                smallestDir = directorySizes[i];
                cout << " *** " << smallestDiffDir << " " << smallestDiff << endl;
            }
        }
    }
    cout << "Final total Part 2: " << smallestDiffDir << " " << smallestDir << endl;
}

void findOneAbove(node* a, node root) {
    if (root.subDir.size() == 0) {
        return;
    }
    for (int i = 0; i < root.subDir.size(); i++) {
        if (root.subDir[i].dir == a->dir) {
            a = &root.subDir[i];
            return;
        } else {
            findOneAbove(a, root.subDir[i]);
        }
    }
    return;
}

int sumDirectories(node root) {
    int tot = 0;
    for (int i = 0; i < root.dirFiles.size(); i++) {
        tot += root.dirFiles[i].size;
    }
    for (int i = 0; i < root.subDir.size(); i++) {
        tot += sumDirectories(root.subDir[i]);
    }

    //cout << root.dir << " " << tot << endl;
    directorySizes.push_back(tot);
    directories.push_back(root.dir);
    return tot;
}