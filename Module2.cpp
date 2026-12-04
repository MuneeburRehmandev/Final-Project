#include "Module2.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;
int readWords(string arrw[],int size) {
    string word;
    ifstream gmfile("words.txt");

    if (!gmfile.is_open()) {
        cout<<"File was not created.";
        return 0;
    }

    int count= 0;
    while (count<size && gmfile >> arrw[count]) {

            count++;
    }
    return count;

}

string getRandomWord(string arrw[],int count) {
   if (count==0) {
       return"";
   }
    srand(time(0));
    int randomIndex=rand() % count;
    return arrw[randomIndex];

}

// int main() {
//    srand (time(0));
//     int size=50;
//     string arrw[size];
//     int count=readWords(arrw,size);
//     string secretWord=getRandomWord(arrw,count);
//
// }