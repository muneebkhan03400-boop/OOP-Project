#ifndef FLIP_VERTICAL_H
#define FLIP_VERTICAL_H
#include "filter.h"
// Mirrors the image top-to-bottom.
// Swaps row[r] with row[height-1-r] for the top half.
class flip_vertical : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Flip Vertical"; }
};
#endif
