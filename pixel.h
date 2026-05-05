#ifndef PIXEL_H
#define PIXEL_H
#include <iostream>

// Represents one pixel: three colour channels R, G, B each in [0, 255].
class pixel {
private:
    int r, g, b; // private — access only through getters/setters

public:
    pixel();                         // default: black (0,0,0)
    pixel(int r_val, int g_val, int b_val);

    int  get_r() const;
    int  get_g() const;
    int  get_b() const;
    void set_rgb(int r_val, int g_val, int b_val); // sets all three at once

    // Clamps val to [0,255] — prevents channel overflow/underflow
    static int clamp(int val);

    // Maps brightness to an ASCII character for terminal preview
    char to_ascii() const;

    // Blends two pixels by adding channels (result is clamped)
    pixel operator+(const pixel& other) const;

    // Prints the ASCII character of this pixel to the stream
    friend std::ostream& operator<<(std::ostream& os, const pixel& p);
};

#endif
