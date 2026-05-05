// STB single-header libraries are implemented here.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "image_io_manager.h"
#include <iostream>

using std::cout;
using std::endl;

// load_jpg_png 
// stbi_load decodes the file into a flat unsigned char array:
//   data[ (row * width + col) * 3 + channel ]  where channel 0=R 1=G 2=B
// We walk that flat array and copy each pixel into the image grid.
bool image_io_manager::load_jpg_png(const char* path, image*& img) {
    int w = 0, h = 0, ch = 0;
    // Last arg '3' forces RGB output even if the file has an alpha channel
    unsigned char* data = stbi_load(path, &w, &h, &ch, 3);
    if (!data) {
        cout << "Error: could not load: " << path << endl;
        return false;
    }

    img = new image(w, h); // allocate grid on heap
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            int idx = (r * w + c) * 3;
            img->at(r, c).set_rgb(data[idx], data[idx+1], data[idx+2]);
        }
    }
    stbi_image_free(data); // stb allocated the raw buffer — stb must free it
    cout << "Loaded: " << w << "x" << h
         << " (" << (w * h) << " pixels)" << endl;
    return true;
}

// save_png
// Builds a flat RGB buffer from the image grid then hands it to stb_image_write.
// stride = width * 3 bytes (R,G,B packed, no padding between rows).
bool image_io_manager::save_png(const char* path, image& img) {
    int w = img.get_width(), h = img.get_height();
    unsigned char* data = new unsigned char[w * h * 3];

    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            int idx = (r * w + c) * 3;
            data[idx]   = (unsigned char)img.at(r, c).get_r();
            data[idx+1] = (unsigned char)img.at(r, c).get_g();
            data[idx+2] = (unsigned char)img.at(r, c).get_b();
        }
    }

    int ok = stbi_write_png(path, w, h, 3, data, w * 3);
    delete[] data;

    if (ok) cout << "Saved: " << path << endl;
    else    cout << "Error: could not save: " << path << endl;
    return ok != 0;
}
