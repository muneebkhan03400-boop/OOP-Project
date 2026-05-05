#include "flip_horizontal.h"

void flip_horizontal::apply(image& img) {
    int h = img.get_height(), w = img.get_width();
    for (int r = 0; r < h; r++) {
        // Only iterate to w/2 — swapping handles both sides at once
        for (int c = 0; c < w / 2; c++) {
            pixel tmp            = img.at(r, c);
            img.at(r, c)         = img.at(r, w - 1 - c);
            img.at(r, w - 1 - c) = tmp;
        }
    }
}
