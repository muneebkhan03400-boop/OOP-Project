#ifndef CATALOG_MANAGER_H
#define CATALOG_MANAGER_H

// One row from catalog.txt
struct catalog_entry {
    int  id;
    char name[30];
    char category[25];
    bool is_enabled;
    catalog_entry() : id(0), is_enabled(true) { name[0]='\0'; category[0]='\0'; }
};

// Centralises all reads and writes to catalog.txt.
// All methods are static — no object needed.
class catalog_manager {
private:
    static int count_lines(); // counts non-empty lines in catalog.txt

public:
    // Returns heap array; caller must delete[]. Sets count.
    static catalog_entry* load_catalog(int& count);

    // Writes all entries back to catalog.txt (trunc + rewrite)
    static void save_catalog(const catalog_entry* arr, int count);

    // Flips is_enabled for the given filter ID and saves immediately
    static void toggle_filter(int id);

    static void display_catalog();

    // Creates catalog.txt with default 10 filters if file is empty/missing
    static void seed_if_empty();
};

#endif
