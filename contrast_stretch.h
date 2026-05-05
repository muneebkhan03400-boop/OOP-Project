#ifndef CONTRAST_STRETCH_H
#define CONTRAST_STRETCH_H
#include "filter.h"

// Linearly stretches the pixel values so the darkest pixel becomes 0
// and the brightest becomes 255 — maximises the contrast of the image.
// Formula per channel: new = (val - globalMin) * 255 / (globalMax - globalMin)
class contrast_stretch : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Contrast Stretch"; }
};
#endif
