#include "invert.h"

void invert::apply(image& img) {
    for (int r = 0; r < img.get_height(); r++) {
        for (int c = 0; c < img.get_width(); c++) {
            pixel& p = img.at(r, c);
            // 255 - value flips each channel: 0→255, 255→0
            p.set_rgb(255 - p.get_r(),
                      255 - p.get_g(),
                      255 - p.get_b());
        }
    }
}
