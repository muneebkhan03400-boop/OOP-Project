#include "image.h"
#include <iostream>
#include <iomanip>

using std::cout;
using std::endl;

// constructor: allocates a height x width grid on the heap 
image::image(int w, int h) : width(w), height(h) {
    pixels = new pixel*[height];          // allocate array of row pointers
    for (int i = 0; i < height; i++)
        pixels[i] = new pixel[width];    // allocate each row
}

//  deep-copy constructor 
// Creates its own heap grid and copies every pixel — does NOT share memory
// with the original. BoxBlur uses this to get an unmodified snapshot.
image::image(const image& other) : width(other.width), height(other.height) {
    pixels = new pixel*[height];
    for (int i = 0; i < height; i++) {
        pixels[i] = new pixel[width];
        for (int j = 0; j < width; j++)
            pixels[i][j] = other.pixels[i][j]; // copy pixel by pixel
    }
}

// destructor: free every row, then the pointer array
image::~image() {
    for (int i = 0; i < height; i++)
        delete[] pixels[i];
    delete[] pixels;
}

int    image::get_width()  const { return width;  }
int    image::get_height() const { return height; }

// Returns a reference so the caller can both read and modify the pixel
pixel& image::at(int row, int col) { return pixels[row][col]; }

// ASCII preview
// Scales the image down to fit the terminal (max 80 wide, 40 tall).
// Uses proportional index mapping so every part of the image is represented.
void image::display_ascii() {
    int dw = (width  < 80) ? width  : 80;
    int dh = (height < 40) ? height : 40;

    // top border
    cout << endl;
    for (int i = 0; i < dw + 2; i++) cout << '-';
    cout << endl;
    cout << " Preview: " << width << "x" << height
         << " px  (showing " << dw << "x" << dh << ")" << endl;
    for (int i = 0; i < dw + 2; i++) cout << '-';
    cout << endl;

    for (int r = 0; r < dh; r++) {
        // map display row r to the nearest source row
        int sr = (dh > 1) ? (r * (height - 1) / (dh - 1)) : 0;
        cout << '|';
        for (int c = 0; c < dw; c++) {
            int sc = (dw > 1) ? (c * (width - 1) / (dw - 1)) : 0;
            cout << pixels[sr][sc]; // operator<< prints the ASCII char
        }
        cout << '|' << endl;
    }

    // bottom border
    for (int i = 0; i < dw + 2; i++) cout << '-';
    cout << endl << std::flush;
}

// save_to_file 
// Satisfies the pure-virtual from saveable.
// Actual PNG writing is done in image_io_manager::save_png() to avoid
// a circular include (image.h cannot include image_io_manager.h).
void image::save_to_file(const char* path) {
    cout << "Use image_io_manager::save_png() to write: " << path << endl;
}
