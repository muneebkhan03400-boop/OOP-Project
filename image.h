#ifndef IMAGE_H
#define IMAGE_H
#include "pixel.h"
#include "saveable.h"

class filter_session; // forward declaration — needed for friend

// Stores a 2-D grid of pixel objects on the heap (pixel**).
// Inherits saveable so it satisfies the Saveable interface in the UML.
// filter_session is declared a friend so it can access the pixel grid directly.
class image : public saveable {
private:
    pixel** pixels; // heap-allocated 2-D array: pixels[row][col]
    int     width;
    int     height;

public:
    image(int w, int h);           // allocates the grid
    image(const image& other);     // deep-copy constructor — own copy of every pixel
    ~image();                      // destructor — frees every row then the array

    int    get_width()  const;
    int    get_height() const;
    pixel& at(int row, int col);   // direct reference to a pixel (read/write)

    void display_ascii();          // prints scaled ASCII preview in terminal
    void save_to_file(const char* path) override; // satisfies saveable interface

    friend class filter_session;   // friend: can touch pixels directly
};

#endif
