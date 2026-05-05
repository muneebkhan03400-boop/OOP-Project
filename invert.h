#ifndef INVERT_H
#define INVERT_H
#include "filter.h"

// Inverts every channel: new = 255 - old.
// Creates a photographic negative effect.
class invert : public filter {
public:
    void apply(image& img) override;
    const char* get_name() const override { return "Invert"; }
};
#endif
