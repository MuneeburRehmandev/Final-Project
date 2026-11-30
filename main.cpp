#include <iostream>
#include <cctype>
#include <string>
#include "Module1.h" // to use module 1 functions
#include "Module2.h" // to use module 2 functions
#include "Module3.h" // module 3 functions
using namespace std;
int MAX_WORDS=1000;
int MAX_TRIES=6;
int main() {
    Readme(); // readme for rules
    string inputword; // for word input
    int choice=-1; // choice for menu
    string dictionary[MAX_WORDS];
    while (choice!=0) {
        mainmenu(); // main menu
        cin >> choice;
        switch (choice) {
            case 1: {
                int i=0;
                while (i<MAX_TRIES){
                    if (iswordvalid(inputword)) {
                        if (doeswordexistindic(dictionary, MAX_WORDS, inputword)) {
                            cout << "Word exists inside dictionary!" << endl;
                        }
                        else {
                            cout << "Word doesnt exist in dictionary" << endl;
                        }
                    }
                    else {
                        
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