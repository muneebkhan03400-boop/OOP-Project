#ifndef GREEN_CHANNEL_ONLY_H
#define GREEN_CHANNEL_ONLY_H
#include "filter.h"
// Keeps only the Green channel; sets Red and Blue to 0.
class green_channel_only : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Green Channel Only"; }
};
#endif
