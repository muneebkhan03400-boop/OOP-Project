#include "utils.h"
#include <iostream>
#include <iomanip>

using std::cout;
using std::cin;
using std::endl;

// string helpers

int str_len(const char* s) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

// Copies up to maxLen-1 chars then appends '\0'
void str_copy(char* dst, const char* src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

// Returns true only if both strings are identical
bool str_cmp(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i]; // both must end at same point
}

// validation 

bool valid_cnic(const char* cnic) {
    if (str_len(cnic) != 13) return false;
    for (int i = 0; i < 13; i++)
        if (cnic[i] < '0' || cnic[i] > '9') return false;
    return true;
}

bool valid_password(const char* pwd) {
    if (str_len(pwd) != 9) return false;
    bool hasUpper = false, hasDigit = false;
    for (int i = 0; i < 9; i++) {
        if (pwd[i] >= 'A' && pwd[i] <= 'Z') hasUpper = true;
        if (pwd[i] >= '0' && pwd[i] <= '9') hasDigit = true;
    }
    return hasUpper && hasDigit;
}

bool valid_gender(const char* g) {
    return str_cmp(g,"M") || str_cmp(g,"F") || str_cmp(g,"Other") ||
           str_cmp(g,"m") || str_cmp(g,"f") || str_cmp(g,"other");
}

// safe input

// Keeps retrying until the user types a valid integer
int read_int(const char* prompt) {
    int val = 0;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(1000, '\n'); // discard rest of line
            return val;
        }
        cin.clear();               // reset failbit
        cin.ignore(1000, '\n');    // flush bad input
        cout << "  Invalid — enter a number: " << endl;
    }
}

// Uses getline so spaces in paths/names are captured correctly
void read_line(const char* prompt, char* buf, int maxLen) {
    cout << prompt;
    cin.getline(buf, maxLen);
    // If empty, a leftover '\n' was consumed — read one more time
    if (buf[0] == '\0') cin.getline(buf, maxLen);
}
