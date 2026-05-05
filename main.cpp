#include <iostream>
#include <iomanip>
#include "utils.h"
#include "admin.h"
#include "customer.h"
#include "customer_manager.h"
#include "catalog_manager.h"

using std::cout;
using std::endl;

// admin login

static void admin_login() {
    cout << endl << "=== Admin Login ===" << endl;
    char u[20], p[15];
    read_line("Username (admin): ", u, 20);
    read_line("Password        : ", p, 15);

    admin a;
   // username= admin      password="Admin@123"
    bool uOk = str_cmp(u, "admin");
    bool pOk = str_cmp(p, "Admin@123");
    if (uOk && pOk) {
        a.show_menu();
    } else {
        cout << "Invalid admin credentials." << endl;
    }
}

// customer login 

static void customer_login() {
    cout << endl << "=== Customer Login ===" << endl;
    const int MAX_TRIES = 3;
    int tries = 0;

    while (tries < MAX_TRIES) {
        char cnic_buf[14], pass_buf[10];
        read_line("CNIC     : ", cnic_buf, 14);
        read_line("Password : ", pass_buf, 10);

        int count = 0;
        customer_record* arr = customer_manager::load_customers(count);
        int idx = customer_manager::find_by_cnic(cnic_buf, arr, count);

        if (idx == -1) {
            cout << "CNIC not found." << endl;
            delete[] arr; tries++; continue;
        }
        if (arr[idx].is_blocked) {
            cout << "Account blocked. Contact admin." << endl;
            delete[] arr; return;
        }
        if (!str_cmp(arr[idx].password, pass_buf)) {
            tries++;
            cout << "Wrong password. Attempts left: " << (MAX_TRIES-tries) << endl;
            delete[] arr; continue;
        }
        // Success
        customer* c = new customer(arr[idx].cnic,
                                    arr[idx].password,
                                    arr[idx].full_name);
        delete[] arr;
        c->show_menu();
        delete c;
        return;
    }
    cout << "Too many failed attempts. Returning to main menu." << endl;
}

//registration 

static void register_customer() {
    cout << endl << "=== New Customer Registration ===" << endl;
    customer_record rec;

    // CNIC
    while (true) {
        read_line("CNIC (13 digits): ", rec.cnic, 14);
        if (!valid_cnic(rec.cnic)) {
            cout << "  CNIC must be exactly 13 digits." << endl; continue;
        }
        if (customer_manager::is_cnic_blocked(rec.cnic)) {
            cout << "This CNIC is blocked." << endl; return;
        }
        int count = 0;
        customer_record* arr = customer_manager::load_customers(count);
        int idx = customer_manager::find_by_cnic(rec.cnic, arr, count);
        delete[] arr;
        if (idx != -1) { cout << "Already registered. Please login." << endl; return; }
        break;
    }

    // Password
    while (true) {
        read_line("Password (9 chars, 1 upper, 1 digit): ", rec.password, 10);
        if (!valid_password(rec.password)) {
            cout << "  Must be exactly 9 characters, >= 1 uppercase, >= 1 digit." << endl;
            continue;
        }
        char confirm[10];
        read_line("Confirm Password: ", confirm, 10);
        if (!str_cmp(rec.password, confirm)) {
            cout << "  Passwords do not match." << endl; continue;
        }
        break;
    }

    read_line("Full Name   : ", rec.full_name, 50);

    while (true) {
        read_line("Gender (M/F/Other): ", rec.gender, 8);
        if (valid_gender(rec.gender)) break;
        cout << "  Enter M, F, or Other." << endl;
    }

    read_line("Phone Number: ", rec.phone, 16);
    read_line("City        : ", rec.city,  30);
    rec.is_blocked = false;

    customer_manager::append_customer(rec);
    cout << endl << "Registration successful! You can now login." << endl;
}

// main 

int main() {
    catalog_manager::seed_if_empty();

    cout << "=============================================" << endl;
    cout << "         IMAGE FILTER STUDIO                 " << endl;
    cout << "=============================================" << endl;

    int choice = 0;
    do {
        cout << endl;
        cout << "|==========================================|" << endl;
        cout << "|          IMAGE FILTER STUDIO             |" << endl;
        cout << "|==========================================|" << endl;
        cout << "|  1. Admin Login                          |" << endl;
        cout << "|  2. Customer Login                       |" << endl;
        cout << "|  3. New Customer? Register here          |" << endl;
        cout << "|  4. Exit                                 |" << endl;
        cout << "|==========================================|" << endl;
        choice = read_int("Your choice: ");
        switch (choice) {
            case 1: admin_login();       break;
            case 2: customer_login();    break;
            case 3: register_customer(); break;
            case 4: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid. Enter 1-4." << endl;
        }
    } while (choice != 4);

    return 0;
}
