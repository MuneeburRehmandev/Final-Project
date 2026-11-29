#include <iostream>
#include <cctype>
#include <string>
#include "Module1.h" // to use module 1 functions
#include "Module2.h" // to use module 2 functions
using namespace std;
int main() {
    Readme(); // readme for rules
    string inputword; // for word input
    int choice=-1; // choice for menu
    while (choice!=0) {
        mainmenu(); // main menu
        cin >> choice;
        switch (choice) {
            case 1: {
                cout << iswordvalid(inputword);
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