#ifndef FILTER_SESSION_H
#define FILTER_SESSION_H
#include "filter.h"

// Manages the ordered list of filters the customer wants to apply.
// Stores filter* pointers — runtime polymorphism decides which apply() runs.
// Uses a dynamic array (filter**) that doubles in capacity when full.
class filter_session {
private:
    filter** pipeline;    // heap array of filter pointers
    int      filter_count;
    int      capacity;    // current allocated size of pipeline[]

    void grow(); // doubles capacity when pipeline is full

public:
    filter_session();
    ~filter_session(); // deletes every filter in the pipeline

    // Adds a filter and returns *this — enables method chaining:
    //   session.add_filter(new grayscale()).add_filter(new invert());
    filter_session& add_filter(filter* f);

    // Applies every filter in order; shows ASCII preview after each one
    void apply_all(image& img);

    void show_pipeline() const;
    void clear();

    int         get_count()            const;
    const char* get_filter_name(int i) const;
};

#endif
