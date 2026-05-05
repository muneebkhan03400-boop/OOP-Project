#include "session_manager.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using std::cout;
using std::endl;

int session_manager::count_lines() {
    std::ifstream f("sessions.txt");
    if (!f.is_open()) return 0;
    int cnt = 0; char buf[512];
    while (f.getline(buf, 512)) if (buf[0] != '\0') cnt++;
    return cnt;
}

void session_manager::append_session(const char* cnic,
                                      const char* timestamp,
                                      const char* filters,
                                      const char* output_file) {
    std::ofstream f("sessions.txt", std::ios::app);
    if (!f.is_open()) { cout << "Error: cannot open sessions.txt" << endl; return; }
    f << cnic << "|" << timestamp << "|" << filters << "|" << output_file << endl;
}

static void print_session_header() {
    cout << std::left
         << std::setw(15) << "CNIC"
         << std::setw(18) << "Timestamp"
         << std::setw(30) << "Filters"
         << "Output File" << endl;
    for (int _i=0;_i<85;_i++) cout<<'-'; cout << endl;
}

static void print_session_line(const char* line) {
    // Parse cnic|timestamp|filters|output
    char cnic[14]="", ts[20]="", flt[128]="", out[60]="";
    const char* p = line; int ti;
    #define SNEXT(dst, maxLen) \
        ti=0; while(*p && *p!='|' && ti<maxLen-1) dst[ti++]=*p++; dst[ti]='\0'; if(*p=='|') p++;
    SNEXT(cnic,14) SNEXT(ts,20) SNEXT(flt,128) SNEXT(out,60)
    #undef SNEXT
    cout << std::left
         << std::setw(15) << cnic
         << std::setw(18) << ts
         << std::setw(30) << flt
         << out << endl;
}

void session_manager::load_sessions(const char* cnic) {
    std::ifstream f("sessions.txt");
    if (!f.is_open()) { cout << "  No sessions found." << endl; return; }
    char line[512];
    bool found = false;
    // print header on first match
    while (f.getline(line, 512)) {
        if (line[0] == '\0') continue;
        // check if line starts with cnic
        bool match = true;
        for (int i = 0; cnic[i] != '\0'; i++)
            if (line[i] != cnic[i]) { match = false; break; }
        if (!match) continue;
        if (!found) { print_session_header(); found = true; }
        print_session_line(line);
    }
    if (!found) cout << "  No sessions found for this account." << endl;
}

void session_manager::load_all_sessions() {
    std::ifstream f("sessions.txt");
    if (!f.is_open()) { cout << "  No sessions recorded yet." << endl; return; }
    char line[512]; bool first = true;
    while (f.getline(line, 512)) {
        if (line[0] == '\0') continue;
        if (first) { print_session_header(); first = false; }
        print_session_line(line);
    }
    if (first) cout << "  No sessions recorded yet." << endl;
}

int session_manager::count_by_cnic(const char* cnic) {
    std::ifstream f("sessions.txt");
    if (!f.is_open()) return 0;
    char line[512]; int cnt = 0;
    while (f.getline(line, 512)) {
        if (line[0] == '\0') continue;
        bool match = true;
        for (int i = 0; cnic[i] != '\0'; i++)
            if (line[i] != cnic[i]) { match = false; break; }
        if (match) cnt++;
    }
    return cnt;
}
