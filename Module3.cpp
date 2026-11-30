#include <iostream>
#include <string>
#include "Module3.h"
using namespace std;
bool doeswordexistindic(const string dictionary[], int totalwords, const string &guess) {
    int low =0;
    int high = totalwords-1;
    while (!(low>high)) {
        int mid = low + (high-low)/2;
        if (dictionary[mid]==guess) {
            return true;
        }
        else if (guess<dictionary[mid]) {
            high=mid-1;
        }
        else if (guess>dictionary[mid]) {
            low=mid+1;
        }

    }
    return false;
}