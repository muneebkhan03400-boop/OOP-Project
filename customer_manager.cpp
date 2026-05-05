#include "customer_manager.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using std::cout;
using std::endl;

int customer_manager::count_lines() {
    std::ifstream f("customers.txt");
    if (!f.is_open()) return 0;
    int cnt = 0; char buf[256];
    while (f.getline(buf, 256)) if (buf[0] != '\0') cnt++;
    return cnt;
}

// Parse "cnic|password|fullname|gender|phone|city|blocked"
static customer_record parse_customer(char* line) {
    customer_record r;
    char* tok = line;
    int ti;

    // Helper lambda-like inline parse per field
    #define NEXT_FIELD(dst, maxLen) \
        ti = 0; \
        while (*tok && *tok != '|' && ti < maxLen-1) { dst[ti++] = *tok++; } \
        dst[ti] = '\0'; \
        if (*tok == '|') tok++;

    NEXT_FIELD(r.cnic,      14)
    NEXT_FIELD(r.password,  10)
    NEXT_FIELD(r.full_name, 50)
    NEXT_FIELD(r.gender,     8)
    NEXT_FIELD(r.phone,     16)
    NEXT_FIELD(r.city,      30)
    char blocked[4]; NEXT_FIELD(blocked, 4)
    r.is_blocked = (blocked[0] == '1');
    #undef NEXT_FIELD
    return r;
}

customer_record* customer_manager::load_customers(int& count) {
    count = count_lines();
    customer_record* arr = new customer_record[(count > 0) ? count : 1];
    count = 0;
    std::ifstream f("customers.txt");
    if (!f.is_open()) return arr;
    char line[256];
    while (f.getline(line, 256))
        if (line[0] != '\0') arr[count++] = parse_customer(line);
    return arr;
}

void customer_manager::save_customers(const customer_record* arr, int count) {
    std::ofstream f("customers.txt", std::ios::trunc);
    if (!f.is_open()) { cout << "Error: cannot open customers.txt" << endl; return; }
    for (int i = 0; i < count; i++) {
        f << arr[i].cnic     << "|" << arr[i].password << "|"
          << arr[i].full_name << "|" << arr[i].gender  << "|"
          << arr[i].phone    << "|" << arr[i].city     << "|"
          << (arr[i].is_blocked ? 1 : 0) << endl;
    }
}

void customer_manager::append_customer(const customer_record& rec) {
    std::ofstream f("customers.txt", std::ios::app);
    if (!f.is_open()) { cout << "Error: cannot open customers.txt" << endl; return; }
    f << rec.cnic     << "|" << rec.password << "|"
      << rec.full_name << "|" << rec.gender  << "|"
      << rec.phone    << "|" << rec.city     << "|"
      << (rec.is_blocked ? 1 : 0) << endl;
}

int customer_manager::find_by_cnic(const char* cnic,
                                    const customer_record* arr, int count) {
    for (int i = 0; i < count; i++)
        if (str_cmp(arr[i].cnic, cnic)) return i;
    return -1;
}

bool customer_manager::is_cnic_blocked(const char* cnic) {
    std::ifstream f("blocked_cnics.txt");
    if (!f.is_open()) return false;
    char line[20];
    while (f.getline(line, 20))
        if (str_cmp(line, cnic)) return true;
    return false;
}

void customer_manager::block_customer(const char* cnic) {
    // Set flag in customers.txt
    int count = 0;
    customer_record* arr = load_customers(count);
    for (int i = 0; i < count; i++)
        if (str_cmp(arr[i].cnic, cnic)) arr[i].is_blocked = true;
    save_customers(arr, count);
    delete[] arr;
    // Append to blocked_cnics.txt
    std::ofstream bf("blocked_cnics.txt", std::ios::app);
    if (bf.is_open()) bf << cnic << endl;
}

void customer_manager::delete_customer(const char* cnic) {
    int count = 0;
    customer_record* arr = load_customers(count);
    // read-skip-rewrite
    customer_record* tmp = new customer_record[(count > 0) ? count : 1];
    int newCount = 0;
    for (int i = 0; i < count; i++)
        if (!str_cmp(arr[i].cnic, cnic)) tmp[newCount++] = arr[i];
    save_customers(tmp, newCount);
    delete[] arr;
    delete[] tmp;
}

void customer_manager::display_all() {
    int count = 0;
    customer_record* arr = load_customers(count);
    if (count == 0) { cout << "  No customers registered." << endl; delete[] arr; return; }
    cout << std::left
         << std::setw(15) << "CNIC"
         << std::setw(20) << "Full Name"
         << std::setw(8)  << "Gender"
         << std::setw(15) << "Phone"
         << std::setw(12) << "City"
         << "Blocked" << endl;
    for (int _i=0;_i<76;_i++) cout<<'-'; cout << endl;
    for (int i = 0; i < count; i++) {
        cout << std::setw(15) << arr[i].cnic
             << std::setw(20) << arr[i].full_name
             << std::setw(8)  << arr[i].gender
             << std::setw(15) << arr[i].phone
             << std::setw(12) << arr[i].city
             << (arr[i].is_blocked ? "YES" : "no") << endl;
    }
    delete[] arr;
}
