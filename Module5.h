#pragma once
#include <string>
using namespace std;
const int rows=6;
const int columns=5;
struct characterinfo { // takes in letter and its status whether its correct, at wrong place, or doesnt exist
    char letter;
    int status;
};
struct box { // this is actual grid which contains the words to be displayed on screen
    characterinfo grid[rows][columns];
};
void wordinsidegrid(box &gamebox, int row,  const string &guess, const int status[]); // takes word from user input variable to grid and gives colour according to its status
void newtable(box &gamebox); // creates grid and assigns underscore to each box

void displayingrid(const box &gamebox); // displays whole grid on screen 
