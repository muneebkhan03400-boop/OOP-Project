#ifndef ADMIN_H
#define ADMIN_H
#include "user.h"
#include "customer_manager.h"
#include "catalog_manager.h"
#include "session_manager.h"

// Concrete user role: Admin.
// Inherits from user and implements login() and show_menu().
// Admin credentials are hardcoded — no registration screen.
class admin : public user {
private:
    void manage_catalog();    // enable/disable filters
    void manage_customers();  // view, search, block, delete
    void view_all_sessions(); // display every session ever recorded

public:
    admin(); // sets hardcoded cnic and password
    bool login(const char* input_cnic, const char* input_pass) override;
    void show_menu() override;
};

#endif
