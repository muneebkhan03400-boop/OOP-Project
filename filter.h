#ifndef FILTER_H
#define FILTER_H
#include "image.h"

// Abstract base class for all image filters.
// Every concrete filter (Grayscale, Invert, etc.) inherits from this
// and must override apply() — demonstrating polymorphism.
class filter {
protected:
    bool is_enabled; // Admin can disable a filter from the catalog

public:
    filter() : is_enabled(true) {}

    // Virtual destructor: ensures the correct derived destructor
    // is called when deleting through a filter* pointer
    virtual ~filter() {}

    // Pure virtual — forces every subclass to implement its own apply()
    virtual void apply(image& img) = 0;

    // Pure virtual — each filter returns its own display name
    virtual const char* get_name() const = 0;

    bool get_enabled()       const { return is_enabled; }
    void set_enabled(bool e)       { is_enabled = e;    }
};

#endif
