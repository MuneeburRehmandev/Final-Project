#include "Module1.h"
#include <iostream>
#include <string>
#include <cctype>
using namespace std;
bool iswordvalid(string &inputword){
    while (true) {
        cout << "Write your guess word:\n";
        cin.clear();
        cin >> inputword;
        if (inputword.length()!=5) {
            cout << "Invalid Length!\n";
            continue;
        }
        bool isalphabet=false;
        for (int i=0; i<5; i++) {
            if (!isalpha(inputword[i])) {
                cout << "Invalid Word!\n";
                isalphabet = true;
                break;
            }
        }
        if (isalphabet) {
            continue;
        }
        for (int i=0; i<5; i++ ) {
            inputword[i]=toupper(inputword[i]);
        }
        return true;
    }
}
void Readme() {
    const char* RED = "\033[31m"; // ASCII character codes for colours
    const char* YELLOW = "\033[33m";
    const char* GREEN = "\033[32m";
    const char* RESET = "\033[0m"; // to reset next upcoming text colour to white or whatever
    cout << "\"Wordle\" is five alphabets word guess game.\nYou have six tries and invalid inputs wont count.\n\nColor Scheme:\n\n"<< RED << "RED"<<RESET<<": Alphabet doesnt include in word\n"<< YELLOW <<"Yellow"<<RESET<<": Alphabet exists inside actual word but isnt placed correctly\n"<< GREEN <<"Green"<<RESET<<": Alphabet is written in correct place.\n" << RESET;
}
void mainmenu() {
    cout << "\n1. Play game\n2. View Streak\n0. Exit\n\nEnter: ";
}