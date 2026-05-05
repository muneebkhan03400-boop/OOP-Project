#ifndef GRAYSCALE_H
#define GRAYSCALE_H
#include "filter.h"

// Converts a colour image to grayscale.
// Each pixel's R, G, B are all replaced with their average: (R+G+B)/3
class grayscale : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Grayscale"; }
};
#endif
