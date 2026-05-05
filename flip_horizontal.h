#ifndef FLIP_HORIZONTAL_H
#define FLIP_HORIZONTAL_H
#include "filter.h"
// Mirrors the image left-to-right.
// Swaps pixel[row][col] with pixel[row][width-1-col] for the left half.
class flip_horizontal : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Flip Horizontal"; }
};
#endif
