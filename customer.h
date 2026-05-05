#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "user.h"
#include "filter_session.h"
#include "image_io_manager.h"
#include "catalog_manager.h"
#include "session_manager.h"
// Include every filter so make_filter() can instantiate them
#include "grayscale.h"
#include "invert.h"
#include "brightness_adjust.h"
#include "contrast_stretch.h"
#include "red_channel_only.h"
#include "green_channel_only.h"
#include "blue_channel_only.h"
#include "box_blur.h"
#include "flip_horizontal.h"
#include "flip_vertical.h"

// Concrete user role: Customer.
// Owns one image* and one filter_session at a time.
// Inherits from user and implements login() and show_menu().
class customer : public user {
private:
    char full_name[50];
    bool is_blocked;

    image*         current_image; // heap-allocated; deleted in destructor
    filter_session session;       // composed object (not a pointer)
    char           last_timestamp[20];

    void browse_catalog()    const; // show what filters are available
    void load_image_menu();         // load from file or generate test pattern
    void build_pipeline();          // let user pick filters interactively
    void apply_and_save();          // run pipeline, save PNG, open with xdg-open
    void view_history()      const; // print this customer's session records

    // Factory: creates the right concrete filter object for a given catalog ID
    filter* make_filter(int id) const;

    // Helpers for building the output filename and session log string
    void make_timestamp        (char* buf, int len)    const;
    void build_pipeline_string (char* buf, int maxLen) const;

public:
    customer(const char* c_cnic, const char* c_pass, const char* c_name);
    ~customer(); // deletes current_image

    bool login(const char* input_cnic, const char* input_pass) override;
    void show_menu() override;

    bool get_is_blocked() const { return is_blocked; }
};

#endif
