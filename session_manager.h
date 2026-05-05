#ifndef SESSION_MANAGER_H
#define SESSION_MANAGER_H

// Centralises all reads and writes for sessions.txt.
// Format of each line: cnic|timestamp|filtersApplied|outputFile
// All methods are static.
class session_manager {
private:
    static int count_lines();

public:
    // Appends one completed session line to sessions.txt
    static void append_session(const char* cnic,
                                const char* timestamp,
                                const char* filters,
                                const char* output_file);

    // Reads and prints only sessions belonging to the given CNIC
    static void load_sessions(const char* cnic);

    // Reads and prints ALL sessions (used by Admin)
    static void load_all_sessions();

    // Counts how many sessions this CNIC has (shown in customer menu header)
    static int  count_by_cnic(const char* cnic);
};

#endif
