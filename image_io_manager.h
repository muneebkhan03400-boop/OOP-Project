#ifndef IMAGE_IO_MANAGER_H
#define IMAGE_IO_MANAGER_H
#include "image.h"

// Centralises all disk I/O for image files.
// Uses the stb_image / stb_image_write single-header libraries.
// All methods are static — no object needed.
class image_io_manager {
public:
    // Reads a JPG or PNG from disk; creates and fills a new image on the heap.
    // Returns true on success. img pointer is set by this function.
    static bool load_jpg_png(const char* path, image*& img);

    // Writes the image to disk as a PNG file.
    // Returns true on success.
    static bool save_png(const char* path, image& img);
};

#endif
