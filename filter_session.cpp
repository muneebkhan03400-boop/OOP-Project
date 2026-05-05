#include "filter_session.h"
#include <iostream>

using std::cout;
using std::endl;

filter_session::filter_session() : filter_count(0), capacity(10) {
    pipeline = new filter*[capacity]; // start with room for 10 filters
}

filter_session::~filter_session() {
    // Delete every concrete filter object the session owns
    for (int i = 0; i < filter_count; i++)
        delete pipeline[i];
    delete[] pipeline; // then free the pointer array itself
}

// Doubles the capacity when the pipeline is full — no fixed upper limit
void filter_session::grow() {
    capacity *= 2;
    filter** bigger = new filter*[capacity];
    for (int i = 0; i < filter_count; i++)
        bigger[i] = pipeline[i]; // copy old pointers
    delete[] pipeline;
    pipeline = bigger;
}

// Returns *this so calls can be chained: session.add_filter(a).add_filter(b)
filter_session& filter_session::add_filter(filter* f) {
    if (filter_count == capacity) grow(); // expand before inserting
    pipeline[filter_count++] = f;
    return *this;
}

// Walks the pipeline in order; polymorphism picks the correct apply() each time
void filter_session::apply_all(image& img) {
    cout << endl << "=== Applying Pipeline ===" << endl;
    for (int i = 0; i < filter_count; i++) {
        cout << "  [" << (i+1) << "/" << filter_count << "] "
             << pipeline[i]->get_name() << "..." << endl;
        pipeline[i]->apply(img); // virtual dispatch
        img.display_ascii();     // show result after every step
    }
    cout << "Pipeline complete." << endl;
}

void filter_session::show_pipeline() const {
    if (filter_count == 0) { cout << "Pipeline: (empty)" << endl; return; }
    cout << "Pipeline: [ ";
    for (int i = 0; i < filter_count; i++) {
        cout << pipeline[i]->get_name();
        if (i + 1 < filter_count) cout << " -> ";
    }
    cout << " ]" << endl;
}

// Deletes all filter objects and resets count — ready to build a new pipeline
void filter_session::clear() {
    for (int i = 0; i < filter_count; i++) {
        delete pipeline[i];
        pipeline[i] = nullptr;
    }
    filter_count = 0;
}

int filter_session::get_count() const { return filter_count; }

const char* filter_session::get_filter_name(int i) const {
    if (i < 0 || i >= filter_count) return "";
    return pipeline[i]->get_name();
}
