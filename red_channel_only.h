#ifndef RED_CHANNEL_ONLY_H
#define RED_CHANNEL_ONLY_H
#include "filter.h"
// Keeps only the Red channel; sets Green and Blue to 0.
class red_channel_only : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Red Channel Only"; }
};
#endif
