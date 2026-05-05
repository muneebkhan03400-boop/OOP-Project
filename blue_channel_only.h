#ifndef BLUE_CHANNEL_ONLY_H
#define BLUE_CHANNEL_ONLY_H
#include "filter.h"
// Keeps only the Blue channel; sets Red and Green to 0.
class blue_channel_only : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Blue Channel Only"; }
};
#endif
