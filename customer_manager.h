#ifndef CUSTOMER_MANAGER_H
#define CUSTOMER_MANAGER_H

// One row from customers.txt
struct customer_record {
    char cnic[14];
    char password[10];
    char full_name[50];
    char gender[8];
    char phone[16];
    char city[30];
    bool is_blocked;
    customer_record() : is_blocked(false) {
        cnic[0]=password[0]=full_name[0]=gender[0]=phone[0]=city[0]='\0';
    }
};

// Centralises all reads and writes for customers.txt and blocked_cnics.txt.
// All methods are static.
class customer_manager {
private:
    static int count_lines(); // counts non-empty lines in customers.txt

public:
    // Returns heap array; caller must delete[]. Sets count.
    static customer_record* load_customers(int& count);

    // Overwrites customers.txt entirely (trunc + rewrite)
    static void save_customers(const customer_record* arr, int count);

    // Appends one new record to customers.txt
    static void append_customer(const customer_record& rec);

    // Searches by CNIC; returns index in arr or -1 if not found
    static int  find_by_cnic(const char* cnic,
                              const customer_record* arr, int count);

    // Checks blocked_cnics.txt for this CNIC
    static bool is_cnic_blocked(const char* cnic);

    // Sets is_blocked=true in customers.txt AND appends to blocked_cnics.txt
    static void block_customer(const char* cnic);

    // Read-skip-rewrite pattern: loads all, skips the target, saves the rest
    static void delete_customer(const char* cnic);

    static void display_all();
};

#endif
