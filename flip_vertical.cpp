#include "flip_vertical.h"

void flip_vertical::apply(image& img) {
    int h = img.get_height(), w = img.get_width();
    for (int r = 0; r < h / 2; r++) {       // only top half
        for (int c = 0; c < w; c++) {
            pixel tmp  = img.at(r, c);
            img.at(r, c) = img.at(h - 1 - r, c);
            img.at(h - 1 - r, c) = tmp;
        }
    }
}
