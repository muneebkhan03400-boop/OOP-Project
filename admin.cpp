#include "admin.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using std::cout;
using std::endl;

admin::admin() {
    str_copy(cnic,"0000000000000", 14);
    str_copy(password, "Admin@123", 10);
}

bool admin::login(const char* input_cnic, const char* input_pass) {
    return str_cmp(cnic, input_cnic) && str_cmp(password, input_pass);
}

void admin::show_menu() {
    int choice = 0;
    do {
        cout << endl;
        cout << "============================================" << endl;
        cout << "|     ADMIN PANEL : Image Filter Studio    |" << endl;
        cout << "|==========================================|" << endl;
        cout << "|  1. Manage Filter Catalog                |" << endl;
        cout << "|  2. Manage Customers                     |" << endl;
        cout << "|  3. View All Sessions                    |" << endl;
        cout << "|  4. Logout                               |" << endl;
        cout << "|==========================================|" << endl;
        choice = read_int("Your choice: ");
        switch (choice) {
            case 1: manage_catalog();    break;
            case 2: manage_customers();  break;
            case 3: view_all_sessions(); break;
            case 4: cout << "Logging out..." << endl; break;
            default: cout << "Invalid. Enter 1-4." << endl;
        }
    } while (choice != 4);
}

void admin::manage_catalog() {
    int choice = 0;
    do {
        cout << endl << "=== Manage Filter Catalog ===" << endl;
        catalog_manager::display_catalog();
        cout << "1. Toggle filter  2. Back" << endl;
        choice = read_int("Choice: ");
        if (choice == 1) {
            int id = read_int("Filter ID to toggle: ");
            catalog_manager::toggle_filter(id);
            cout << "Filter " << id << " toggled." << endl;
        }
    } while (choice != 2);
}

void admin::manage_customers() {
    int choice = 0;
    do {
        cout << endl << "=== Manage Customers ===" << endl;
        cout << "1. View all  2. Search by CNIC  3. Block  4. Delete  5. Back" << endl;
        choice = read_int("Choice: ");

        if (choice == 1) {
            customer_manager::display_all();
        }
        else if (choice == 2) {
            char cnic_buf[14];
            read_line("Enter CNIC: ", cnic_buf, 14);
            int count = 0;
            customer_record* arr = customer_manager::load_customers(count);
            int idx = customer_manager::find_by_cnic(cnic_buf, arr, count);
            if (idx == -1) {
                cout << "Not found." << endl;
            } else {
                cout << "CNIC    : " << arr[idx].cnic      << endl;
                cout << "Name    : " << arr[idx].full_name << endl;
                cout << "Gender  : " << arr[idx].gender    << endl;
                cout << "Phone   : " << arr[idx].phone     << endl;
                cout << "City    : " << arr[idx].city      << endl;
                cout << "Blocked : " << (arr[idx].is_blocked ? "YES" : "No") << endl;
            }
            delete[] arr;
        }
        else if (choice == 3) {
            char cnic_buf[14];
            read_line("Enter CNIC to block: ", cnic_buf, 14);
            customer_manager::block_customer(cnic_buf);
            cout << "Customer blocked." << endl;
        }
        else if (choice == 4) {
            char cnic_buf[14];
            read_line("Enter CNIC to delete: ", cnic_buf, 14);
            char confirm[4];
            read_line("Sure? (y/n): ", confirm, 4);
            if (confirm[0]=='y' || confirm[0]=='Y') {
                customer_manager::delete_customer(cnic_buf);
                cout << "Deleted." << endl;
            } else cout << "Cancelled." << endl;
        }
    } while (choice != 5);
}

void admin::view_all_sessions() {
    cout << endl << "=== All Sessions ===" << endl;
    session_manager::load_all_sessions();
}
