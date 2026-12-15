#include "Module4.h"
using namespace std;

bool colour(string inputword, string randomword, int status[]) {
    bool used[5] = {false};

    for (int i = 0; i < 5; i++) {
        status[i] = 0;
        if (inputword[i] == randomword[i]) {
            status[i] = 3;
            used[i] = true;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (status[i] == 3) {
            continue;
        }
        bool found = false;
        for (int j = 0; j < 5; j++) {
            if (inputword[i] == randomword[j] && !used[j]) {
                found = true;
                used[j] = true;
                break;
            }
        }
        if (found) {
            status[i] = 2;
        }
        else {
            status[i] = 1;
        }
    }

    for (int m = 0; m < 5; m++) {
        if (status[m] != 3) {
            return false;
        }
    }
    return true;
}
