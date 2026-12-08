#include "Module5.h"
#include <iostream>
using namespace std;
void newtable(box &gamebox) {
    for (int i=0; i<rows;i++) {
        for (int j=0; j<columns;j++) {
            gamebox.grid[i][j].letter = '_';
            gamebox.grid[i][j].status = 0;
        }
    }
}
void displayingrid(const box &gamebox) {
    const char* RED = "\033[31m"; // ASCII codes for colours
    const char* YELLOW = "\033[33m";
    const char* GREEN = "\033[32m";
    const char* RESET = "\033[0m"; // to reset next upcoming text colour to white or whatever
    for (int i=0; i<rows; i++) {
        for (int j=0; j<columns; j++) {
            if (gamebox.grid[i][j].status==0) {
                cout << "[ " << gamebox.grid[i][j].letter << " ] ";
            }
            else if (gamebox.grid[i][j].status==1) {
                cout << "[ " << RED << gamebox.grid[i][j].letter << RESET << " ] ";
            }
            else if (gamebox.grid[i][j].status==2) {
                cout << "[ " << YELLOW << gamebox.grid[i][j].letter << RESET << " ] ";
            }
            else if (gamebox.grid[i][j].status==3) {
                cout << "[ " << GREEN << gamebox.grid[i][j].letter << RESET << " ] ";
            }
        }
        cout << endl;
    }
}
void wordinsidegrid(box &gamebox, int row,  const string &guess, const int status[]) {
    if (row<0 || row>=rows) {
        return;
    }
    for (int i=0; i<columns;i++) {
        gamebox.grid[row][i].letter=guess[i];
        if (status[i]==1) {
            gamebox.grid[row][i].status=1;
        }
        else if (status[i]==2) {
            gamebox.grid[row][i].status=2;
        }
        else if (status[i]==3) {
            gamebox.grid[row][i].status=3;
        }
    }
}