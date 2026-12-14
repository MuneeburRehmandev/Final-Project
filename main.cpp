#ifdef _WIN32 //Asked AI to fix the problem for ANSII colors cuz windows ignores ANSII by default and prints gibrish, so this fixes it.. by enabling ANSII  characters
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enableANSI() {}
#endif

#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Module1.h" // to use module 1 functions
#include "Module2.h" // to use module 2 functions
#include "Module3.h" // module 3 functions
#include "Module4.h"
#include "Module5.h"
#include "Module6.h"

using namespace std;
const int MAX_WORDS=2500;
const int MAX_TRIES=6;
int main() {
    enableANSI();
    Readme(); // readme for rules of game at beginning
    string inputword; // for word input
    string randomword; //random word to test
    int wordsloaded=0; // number of words loaded from words file
    int choice=-1; // choice for menu
    string dictionary[MAX_WORDS];
    wordsloaded = readWords(dictionary, MAX_WORDS);

    GameStats stats;
    loadStats(stats);
    bool won=true;
    int guesses=0;


    srand(time(0));
    while (choice!=0) {
        mainmenu(); // main menu
        cin >> choice;
        switch (choice) {
            case 1: {
                int i=0;
                box grids;
                newtable(grids);
                randomword=getRandomWord(dictionary, wordsloaded);
                while (i<MAX_TRIES){
                    int status[5]{};
                    if (iswordvalid(inputword)) {
                        if (doeswordexistindic(dictionary, wordsloaded, inputword)) {
                            if (colour(inputword, randomword, status)) {
                                wordinsidegrid(grids,i, inputword, status);
                                displayingrid(grids);
                                cout << "Correct! The word was " << randomword << endl;
                                break;
                            }
                            wordinsidegrid(grids,i, inputword, status);
                            i++;
                        }
                        else {
                            cout << "Word doesnt exist in dictionary" << endl;
                        }
                        displayingrid(grids);
                        if (i==6) {
                            cout << "Correct Word Was " << randomword << endl;
                        }
                    }
                }

                updateStats(stats,won,guesses);
                saveGameHistory(won, guesses);


            }
                break;
                case 2: {
                    displayStats(stats);

                    
                }
                break;
                case 0: {
                    break;
                }
            }
        }
    }