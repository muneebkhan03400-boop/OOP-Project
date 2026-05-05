#include "grayscale.h"

void grayscale::apply(image& img) {
    for (int r = 0; r < img.get_height(); r++) {
        for (int c = 0; c < img.get_width(); c++) {
            pixel& p = img.at(r, c);
            int avg = (p.get_r() + p.get_g() + p.get_b()) / 3; // average brightness
            p.set_rgb(avg, avg, avg); // equal R=G=B produces gray
        }
    }
}
