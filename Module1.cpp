#include "Module1.h"
#include <cctype>
using namespace std;

bool iswordvalid(string &inputword) {
    if (inputword.length() != 5) {
        return false;
    }
    for (int i = 0; i < 5; i++) {
        if (!isalpha((unsigned char)inputword[i])) {
            return false;
        }
        inputword[i] = toupper((unsigned char)inputword[i]);
    }
    return true;
}
