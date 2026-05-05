#include "catalog_manager.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using std::cout;
using std::endl;

int catalog_manager::count_lines() {
    std::ifstream f("catalog.txt");
    if (!f.is_open()) return 0;
    int cnt = 0; char buf[256];
    while (f.getline(buf, 256)) if (buf[0] != '\0') cnt++;
    return cnt;
}

catalog_entry* catalog_manager::load_catalog(int& count) {
    count = count_lines();
    catalog_entry* arr = new catalog_entry[(count > 0) ? count : 1];
    count = 0;
    std::ifstream f("catalog.txt");
    if (!f.is_open()) return arr;
    char line[256];
    while (f.getline(line, 256)) {
        if (line[0] == '\0') continue;
        catalog_entry e;
        // Parse: id|name|category|enabled
        char* tok = line;
        // id
        char tmp[10]; int ti = 0;
        while (*tok && *tok != '|') tmp[ti++] = *tok++;
        tmp[ti] = '\0'; e.id = 0;
        for (int i = 0; tmp[i]; i++) e.id = e.id*10 + (tmp[i]-'0');
        if (*tok == '|') tok++;
        // name
        ti = 0;
        while (*tok && *tok != '|') e.name[ti++] = *tok++;
        e.name[ti] = '\0';
        if (*tok == '|') tok++;
        // category
        ti = 0;
        while (*tok && *tok != '|') e.category[ti++] = *tok++;
        e.category[ti] = '\0';
        if (*tok == '|') tok++;
        // enabled
        e.is_enabled = (*tok == '1');
        arr[count++] = e;
    }
    return arr;
}

void catalog_manager::save_catalog(const catalog_entry* arr, int count) {
    std::ofstream f("catalog.txt", std::ios::trunc);
    if (!f.is_open()) { cout << "Error: cannot open catalog.txt" << endl; return; }
    for (int i = 0; i < count; i++) {
        f << arr[i].id << "|" << arr[i].name << "|"
          << arr[i].category << "|" << (arr[i].is_enabled ? 1 : 0) << endl;
    }
}

void catalog_manager::toggle_filter(int id) {
    int count = 0;
    catalog_entry* arr = load_catalog(count);
    for (int i = 0; i < count; i++)
        if (arr[i].id == id) arr[i].is_enabled = !arr[i].is_enabled;
    save_catalog(arr, count);
    delete[] arr;
}

void catalog_manager::display_catalog() {
    int count = 0;
    catalog_entry* arr = load_catalog(count);
    cout << std::left
         << std::setw(4)  << "ID"
         << std::setw(22) << "Filter Name"
         << std::setw(18) << "Category"
         << "Status" << endl;
    for (int _i=0;_i<58;_i++) cout<<'-'; cout << endl;
    for (int i = 0; i < count; i++) {
        cout << std::setw(4)  << arr[i].id
             << std::setw(22) << arr[i].name
             << std::setw(18) << arr[i].category
             << (arr[i].is_enabled ? "Enabled" : "DISABLED") << endl;
    }
    delete[] arr;
}

void catalog_manager::seed_if_empty() {
    std::ifstream chk("catalog.txt");
    char line[10]; bool has = false;
    if (chk.is_open() && chk.getline(line,10) && line[0]!='\0') has = true;
    chk.close();
    if (has) return;

    const int N = 10;
    catalog_entry d[N];
    // manually set each
    d[0].id=1;  str_copy(d[0].name,"Grayscale",29);         str_copy(d[0].category,"Pixel Transform",24); d[0].is_enabled=true;
    d[1].id=2;  str_copy(d[1].name,"Invert",29);             str_copy(d[1].category,"Pixel Transform",24); d[1].is_enabled=true;
    d[2].id=3;  str_copy(d[2].name,"Brightness Adjust",29);  str_copy(d[2].category,"Pixel Transform",24); d[2].is_enabled=true;
    d[3].id=4;  str_copy(d[3].name,"Contrast Stretch",29);   str_copy(d[3].category,"Pixel Transform",24); d[3].is_enabled=true;
    d[4].id=5;  str_copy(d[4].name,"Red Channel Only",29);   str_copy(d[4].category,"Pixel Transform",24); d[4].is_enabled=true;
    d[5].id=6;  str_copy(d[5].name,"Green Channel Only",29); str_copy(d[5].category,"Pixel Transform",24); d[5].is_enabled=true;
    d[6].id=7;  str_copy(d[6].name,"Blue Channel Only",29);  str_copy(d[6].category,"Pixel Transform",24); d[6].is_enabled=true;
    d[7].id=8;  str_copy(d[7].name,"Box Blur (3x3)",29);     str_copy(d[7].category,"Spatial Filter",24);  d[7].is_enabled=true;
    d[8].id=9;  str_copy(d[8].name,"Flip Horizontal",29);    str_copy(d[8].category,"Geometric",24);       d[8].is_enabled=true;
    d[9].id=10; str_copy(d[9].name,"Flip Vertical",29);      str_copy(d[9].category,"Geometric",24);       d[9].is_enabled=true;
    save_catalog(d, N);
}
