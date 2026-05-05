#include "contrast_stretch.h"

void contrast_stretch::apply(image& img) {
    int minV = 255, maxV = 0;

    // Pass 1: find the global min and max across ALL channels and ALL pixels
    for (int r = 0; r < img.get_height(); r++) {
        for (int c = 0; c < img.get_width(); c++) {
            pixel& p = img.at(r, c);
            int lo = p.get_r();
            if (p.get_g() < lo) lo = p.get_g();
            if (p.get_b() < lo) lo = p.get_b();
            int hi = p.get_r();
            if (p.get_g() > hi) hi = p.get_g();
            if (p.get_b() > hi) hi = p.get_b();
            if (lo < minV) minV = lo;
            if (hi > maxV) maxV = hi;
        }
    }

    if (maxV == minV) return; // flat image — nothing to stretch

    // Pass 2: apply the stretch formula to every channel
    for (int r = 0; r < img.get_height(); r++) {
        for (int c = 0; c < img.get_width(); c++) {
            pixel& p = img.at(r, c);
            p.set_rgb((p.get_r()-minV)*255/(maxV-minV),
                      (p.get_g()-minV)*255/(maxV-minV),
                      (p.get_b()-minV)*255/(maxV-minV));
        }
    }
}
