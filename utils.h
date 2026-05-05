#ifndef UTILS_H
#define UTILS_H

// Manual string helpers — no <cstring> used
int  str_len (const char* s);
void str_copy(char* dst, const char* src, int maxLen);
bool str_cmp (const char* a, const char* b);

// Input validation rules
bool valid_cnic    (const char* cnic); // exactly 13 digits
bool valid_password(const char* pwd);  // 9 chars, >=1 upper, >=1 digit
bool valid_gender  (const char* g);    // M / F / Other

// Safe console input — clears failbit, handles leftover newlines
int  read_int (const char* prompt);
void read_line(const char* prompt, char* buf, int maxLen);

#endif
