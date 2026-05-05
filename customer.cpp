#include "customer.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <ctime>

using std::cout;
using std::endl;

customer::customer(const char* c_cnic, const char* c_pass, const char* c_name)
    : is_blocked(false), current_image(nullptr) {
    str_copy(cnic,      c_cnic,  14);
    str_copy(password,  c_pass,  10);
    str_copy(full_name, c_name,  50);
    last_timestamp[0] = '\0';
}

customer::~customer() {
    delete current_image; // free the heap image when customer logs out
}

bool customer::login(const char* input_cnic, const char* input_pass) {
    if (is_blocked) return false;
    return str_cmp(cnic, input_cnic) && str_cmp(password, input_pass);
}

// make_timestamp 
// Builds YYYYMMdd_HHmmss
void customer::make_timestamp(char* buf, int len) const {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);

    int y  = t->tm_year + 1900;
    int mo = t->tm_mon  + 1;
    int d  = t->tm_mday;
    int h  = t->tm_hour;
    int mi = t->tm_min;
    int s  = t->tm_sec;

    // Year — 4 digits
    buf[0] = '0' + (y / 1000);
    buf[1] = '0' + (y / 100) % 10;
    buf[2] = '0' + (y / 10)  % 10;
    buf[3] = '0' + (y        % 10);

    // Month — 2 digits
    buf[4] = '0' + (mo / 10);
    buf[5] = '0' + (mo % 10);

    // Day — 2 digits
    buf[6] = '0' + (d / 10);
    buf[7] = '0' + (d % 10);

    buf[8] = '_'; // separator between date and time

    // Hour — 2 digits
    buf[9]  = '0' + (h / 10);
    buf[10] = '0' + (h % 10);

    // Minute — 2 digits
    buf[11] = '0' + (mi / 10);
    buf[12] = '0' + (mi % 10);

    // Second — 2 digits
    buf[13] = '0' + (s / 10);
    buf[14] = '0' + (s % 10);

    buf[15] = '\0';
    (void)len;
}

// build_pipeline_string
// Concatenates filter names separated by '>' into buf.
void customer::build_pipeline_string(char* buf, int maxLen) const {
    buf[0] = '\0';
    int pos = 0;
    for (int i = 0; i < session.get_count(); i++) {
        const char* nm = session.get_filter_name(i);
        for (int j = 0; nm[j] && pos < maxLen - 2; j++)
            buf[pos++] = nm[j];
        if (i + 1 < session.get_count() && pos < maxLen - 2)
            buf[pos++] = '>';
    }
    buf[pos] = '\0';
}

// show_menu 

void customer::show_menu() {
    int choice = 0;
    do {
        int sc = session_manager::count_by_cnic(cnic);

        cout << endl;
        cout << "|==========================================|" << endl;
        cout << "|  Welcome, " << std::left << std::setw(31) << full_name<<"|" << endl;
        cout << "|  Sessions completed: " << std::setw(20) << sc << "|" << endl;
        cout << "|==========================================|" << endl;
        cout << "|  1. Browse Filter Catalog                |" << endl;
        cout << "|  2. Load Image                           |" << endl;
        cout << "|  3. Build Filter Pipeline                |" << endl;
        cout << "|  4. Apply Pipeline & Save Result         |" << endl;
        cout << "|  5. View My Session History              |" << endl;
        cout << "|  6. Logout                               |" << endl;
        cout << "|==========================================|" << endl;

        choice = read_int("Your choice: ");

        switch (choice) {
            case 1: browse_catalog();  break;
            case 2: load_image_menu(); break;
            case 3: build_pipeline();  break;
            case 4: apply_and_save();  break;
            case 5: view_history();    break;
            case 6: cout << "Logging out..." << endl; break;
            default: cout << "Invalid. Enter 1-6." << endl;
        }
    } while (choice != 6);
}

// browse_catalog 

void customer::browse_catalog() const {
    cout << endl << "=== Available Filters ===" << endl;
    catalog_manager::display_catalog();
}

// load_image_menu 

void customer::load_image_menu() {
    cout << endl << "=== Load Image ===" << endl;
    cout << "1. Load from JPG/PNG file" << endl;
    cout << "2. Generate test pattern (64x64)" << endl;
    int choice = read_int("Choice: ");

    // Discard old image and pipeline before loading a new one
    delete current_image;
    current_image = nullptr;
    session.clear();

    if (choice == 1) {
        char path[256];
        read_line("Enter full path to image file: ", path, 256);
        if (!image_io_manager::load_jpg_png(path, current_image)) {
            cout << "Failed to load. Check the path and try again." << endl;
            return;
        }
    } else {
        // Simple gradient: red increases down, green increases right
        current_image = new image(64, 64);
        for (int r = 0; r < 64; r++)
            for (int c = 0; c < 64; c++)
                current_image->at(r, c).set_rgb(r * 4, c * 4, 128);
        cout << "Test pattern generated (64x64)." << endl;
    }

    current_image->display_ascii();
    cout << "Image ready. Build your pipeline (option 3)." << endl;
}

// make_filter
filter* customer::make_filter(int id) const {
    if (id == 3) {
        // Brightness needs a user-supplied amount
        int amt = read_int("Enter brightness amount (-100 to +100): ");
        if (amt < -100) amt = -100;
        if (amt >  100) amt =  100;
        return new brightness_adjust(amt);
    }
    switch (id) {
        case 1:  return new grayscale();
        case 2:  return new invert();
        case 4:  return new contrast_stretch();
        case 5:  return new red_channel_only();
        case 6:  return new green_channel_only();
        case 7:  return new blue_channel_only();
        case 8:  return new box_blur();
        case 9:  return new flip_horizontal();
        case 10: return new flip_vertical();
        default: return nullptr;
    }
}

// build_pipeline 

void customer::build_pipeline() {
    if (!current_image) {
        cout << "Load an image first (option 2)." << endl;
        return;
    }
    session.clear(); // start fresh every time

    // Show only enabled filters from catalog
    int count = 0;
    catalog_entry* cat = catalog_manager::load_catalog(count);

    cout << endl << "=== Build Pipeline ===" << endl;
    cout << "Available Filters:" << endl;
    for (int i = 0; i < count; i++) {
        if (cat[i].is_enabled) {
            cout << "  " << std::setw(2) << cat[i].id
                 << "  " << std::left << std::setw(20) << cat[i].name
                 << "[" << cat[i].category << "]" << endl;
        }
    }
    delete[] cat;

    int id = -1;
    while (id != 0) {
        cout << endl;
        session.show_pipeline();
        id = read_int("Filter ID to add (0=done, -1=clear): ");

        if (id == 0) break;

        if (id == -1) {
            session.clear();
            cout << "Pipeline cleared." << endl;
            continue;
        }

        // Verify the chosen ID exists and is enabled in the catalog
        int cnt2 = 0;
        catalog_entry* cat2 = catalog_manager::load_catalog(cnt2);
        bool found = false, enabled = false;
        for (int i = 0; i < cnt2; i++) {
            if (cat2[i].id == id) {
                found   = true;
                enabled = cat2[i].is_enabled;
                break;
            }
        }
        delete[] cat2;

        if (!found)   { cout << "ID " << id << " not found."   << endl; continue; }
        if (!enabled) { cout << "Filter disabled by admin."     << endl; continue; }

        filter* f = make_filter(id);
        if (f) {
            session.add_filter(f); // method chaining available
            cout << "Added: " << f->get_name() << endl;
        } else {
            cout << "Unknown ID." << endl;
        }
    }

    cout << "Pipeline finalised. ";
    session.show_pipeline();
}

// apply_and_save 

void customer::apply_and_save() {
    if (!current_image) {
        cout << "Load an image first (option 2)." << endl; return;
    }
    if (session.get_count() == 0) {
        cout << "Build a pipeline first (option 3)." << endl; return;
    }

    // Apply every filter; ASCII preview shown after each step
    session.apply_all(*current_image);

    char ans[4];
    read_line("Save result? (y/n): ", ans, 4);
    if (ans[0] != 'y' && ans[0] != 'Y') return;

    // Build output filename: cnic_timestamp.png
    make_timestamp(last_timestamp, 20);

    char outfile[80];
    int i = 0, j = 0;
    // Append cnic
    while (cnic[j] && i < 79)           outfile[i++] = cnic[j++];
    outfile[i++] = '_';
    // Append timestamp
    j = 0;
    while (last_timestamp[j] && i < 79) outfile[i++] = last_timestamp[j++];
    // Append extension
    const char* ext = ".png";
    j = 0;
    while (ext[j] && i < 79)            outfile[i++] = ext[j++];
    outfile[i] = '\0';

    if (!image_io_manager::save_png(outfile, *current_image)) return;

    // Build pipeline string for the session log
    char pipe_str[256];
    build_pipeline_string(pipe_str, 256);

    session_manager::append_session(cnic, last_timestamp, pipe_str, outfile);
    cout << "Session recorded." << endl;

    cout << endl;
    cout << "================================================" << endl;
    cout << "  Saved: " << outfile                             << endl;
    cout << "  (in the folder where you ran the program)"      << endl;
    cout << "================================================" << endl;

    // Open the saved image with Ubuntu's default image viewer
    char cmd[300];
    i = 0; j = 0;
    const char* pre = "xdg-open \"";
    while (pre[j]     && i < 299) cmd[i++] = pre[j++];
    j = 0;
    while (outfile[j] && i < 298) cmd[i++] = outfile[j++];
    cmd[i++] = '"';
    cmd[i++] = ' ';
    cmd[i++] = '&'; // run in background so terminal stays responsive
    cmd[i]   = '\0';

    int ret = system(cmd);
    if (ret != 0)
        cout << "(Auto-open failed — open the file manually)" << endl;
}

// view_history 

void customer::view_history() const {
    cout << endl << "=== My Session History ===" << endl;
    session_manager::load_sessions(cnic);
}
