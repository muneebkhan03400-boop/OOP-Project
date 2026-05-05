#ifndef BRIGHTNESS_ADJUST_H
#define BRIGHTNESS_ADJUST_H
#include "filter.h"

// Adds a fixed amount to every channel.
// Positive amount = brighter, negative = darker.
// pixel::clamp() inside set_rgb() keeps values in [0,255].
class brightness_adjust : public filter {
private:
    int amount; // range: -100 to +100 (user-supplied)
public:
    brightness_adjust(int amt);
    void apply(image& img) override;
    const char* get_name() const override { return "Brightness Adjust"; }
    int get_amount() const { return amount; }
};
#endif
