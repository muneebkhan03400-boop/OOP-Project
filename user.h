#ifndef USER_H
#define USER_H

// Abstract base class for all system users.
// Admin and Customer both inherit from this.
// Uses char[] arrays exactly as specified in the UML diagram.
class user {
protected:
    char cnic[14];     // 13-digit CNIC + null terminator
    char password[10]; // 9-char password + null terminator

public:
    virtual ~user() {}

    // Pure virtual: each role checks credentials in its own way
    virtual bool login(const char* input_cnic, const char* input_pass) = 0;

    // Pure virtual: each role shows its own menu
    virtual void show_menu() = 0;

    const char* get_cnic()     const { return cnic;     }
    const char* get_password() const { return password; }
};

#endif
