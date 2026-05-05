#include "green_channel_only.h"
void green_channel_only::apply(image& img) {
    for (int r = 0; r < img.get_height(); r++)
        for (int c = 0; c < img.get_width(); c++)
            img.at(r,c).set_rgb(0, img.at(r,c).get_g(), 0); // R=0, B=0
}
