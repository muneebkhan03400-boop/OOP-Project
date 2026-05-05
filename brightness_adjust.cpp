#include "brightness_adjust.h"

brightness_adjust::brightness_adjust(int amt) : amount(amt) {}

void brightness_adjust::apply(image& img) {
    for (int r = 0; r < img.get_height(); r++) {
        for (int c = 0; c < img.get_width(); c++) {
            pixel& p = img.at(r, c);
            // Adding amount to each channel; set_rgb clamps via pixel::clamp()
            p.set_rgb(p.get_r() + amount,
                      p.get_g() + amount,
                      p.get_b() + amount);
        }
    }
}
