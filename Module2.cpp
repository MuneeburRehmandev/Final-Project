#include "Module2.h"
#include <fstream>
#include <cstdlib>
#include <string>
using namespace std;

int readWords(string arrw[], int size) {
    ifstream gmfile("words.txt");
    if (!gmfile.is_open()) {
        gmfile.open("../words.txt");
    }
    if (!gmfile.is_open()) {
        return 0;
    }

    int count = 0;
    while (count < size && gmfile >> arrw[count]) {
        // strip UTF-8 BOM if file was saved in Windows Notepad
        if (count == 0 && arrw[0].size() >= 3 &&
            (unsigned char)arrw[0][0] == 0xEF &&
            (unsigned char)arrw[0][1] == 0xBB &&
            (unsigned char)arrw[0][2] == 0xBF) {
            arrw[0].erase(0, 3);
            }
        if (arrw[count].empty()) {
            continue;
        }
        count++;
    }
    return count;
}

string getRandomWord(string arrw[], int count) {
    if (count == 0) {
        return "";
    }
    int randomIndex = rand() % count;
    return arrw[randomIndex];
}
