#include "blue_channel_only.h"
void blue_channel_only::apply(image& img) {
    for (int r = 0; r < img.get_height(); r++)
        for (int c = 0; c < img.get_width(); c++)
            img.at(r,c).set_rgb(0, 0, img.at(r,c).get_b()); // R=0, G=0
}
