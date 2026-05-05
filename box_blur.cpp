#include "box_blur.h"

void box_blur::apply(image& img) {
    // Deep-copy constructor called here — snapshot before any changes
    image copy(img);
    int h = img.get_height(), w = img.get_width();

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            int sr = 0, sg = 0, sb = 0, cnt = 0;

            // Visit all 9 cells of the 3x3 window
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = r + dr, nc = c + dc;
                    // Skip neighbours that fall outside the image boundary
                    if (nr >= 0 && nr < h && nc >= 0 && nc < w) {
                        sr += copy.at(nr, nc).get_r();
                        sg += copy.at(nr, nc).get_g();
                        sb += copy.at(nr, nc).get_b();
                        cnt++;
                    }
                }
            }
            // Write average back into the ORIGINAL image, not the copy
            img.at(r, c).set_rgb(sr/cnt, sg/cnt, sb/cnt);
        }
    }
}
