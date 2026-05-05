#ifndef BOX_BLUR_H
#define BOX_BLUR_H
#include "filter.h"

// Spatial filter: replaces each pixel with the average of its 3x3 neighbourhood.
// IMPORTANT: operates on a deep COPY of the image so already-modified pixels
// do not influence their neighbours (no "bleeding").
// Edge pixels use only the neighbours that exist (no out-of-bounds access).
class box_blur : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Box Blur (3x3)"; }
};
#endif
