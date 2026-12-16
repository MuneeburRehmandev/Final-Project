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

void clearscreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

using namespace std;
const int MAX_WORDS=2500;
const int MAX_TRIES=6;



int main() {
    Readme(); // readme for rules of game at beginning
    string inputword; // for word input
    string randomword; //random word to test
    int wordsloaded=0; // number of words loaded from words file
    int choice=-1; // choice for menu
    string dictionary[MAX_WORDS];
    wordsloaded = readWords(dictionary, MAX_WORDS);

    GameStats stats;
    loadStats(stats);

    srand(time(0));
    while (choice!=0) {
        mainmenu(); // main menu
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        }
        switch (choice) {
            case 1: {
                int i=0;
                bool won=false;
                int guesses=0;
                box grids;
                newtable(grids);
                randomword=getRandomWord(dictionary, wordsloaded);
                clearscreen();
                while (i<MAX_TRIES){
                    int status[5]{};
                    if (iswordvalid(inputword)) {
                        if (doeswordexistindic(dictionary, wordsloaded, inputword)) {
                            if (colour(inputword, randomword, status)) {
                                clearscreen();
                                wordinsidegrid(grids,i, inputword, status);
                                displayingrid(grids);
                                cout << "Correct! The word was " << randomword << endl;
                                won=true;
                                guesses=i+1;
                                break;
                            }
                            clearscreen();
                            wordinsidegrid(grids,i, inputword, status);
                            i++;

                        }
                        else {
                            clearscreen();
                            cout << "Word doesnt exist in dictionary" << endl;
                        }
                        displayingrid(grids);
                        if (i==MAX_TRIES) {
                            cout << "Correct Word Was " << randomword << endl;
                        }
                    }
                }
                updateStats(stats,won,guesses);
                saveGameHistory(won, guesses);
            }
                break;
                case 2: {
                    clearscreen();
                    displayStats(stats);
                }
                break;
                case 0: {
                    break;
                }
            default:
                cout << "Invalid choice. Enter 1, 2, or 0." << endl;
                break;
            }
        }
    }