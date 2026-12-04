#include <iostream>
#include <cctype>
#include <string>
#include "Module1.h" // to use module 1 functions
#include "Module2.h" // to use module 2 functions
#include "Module3.h" // module 3 functions
using namespace std;
const int MAX_WORDS=1000;
const int MAX_TRIES=6;
int main() {
    Readme(); // readme for rules
    string inputword; // for word input
    string randomword; //random word to test
    int wordsloaded=0; // number of words loaded from words file
    int choice=-1; // choice for menu
    string dictionary[MAX_WORDS];
    wordsloaded = readWords(dictionary, MAX_WORDS);
    srand(time(0));
    while (choice!=0) {
        mainmenu(); // main menu
        cin >> choice;
        switch (choice) {
            case 1: {
                int i=0;
                randomword=getRandomWord(dictionary, wordsloaded);
                while (i<MAX_TRIES){
                    if (iswordvalid(inputword)) {
                        if (doeswordexistindic(dictionary, wordsloaded, inputword)) {
                                i++;
                            }
                        }
                        else {
                            cout << "Word doesnt exist in dictionary" << endl;
                        }
                    }
                }
            break;
            case 2: {

            }
            break;
            case 3: {

            }
            break;
            case 0: {
                break;
            }
        }
    }
}