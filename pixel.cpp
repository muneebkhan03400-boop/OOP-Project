#include "pixel.h"

// Default constructor — black pixel
pixel::pixel() : r(0), g(0), b(0) {}

// Parameterised constructor — clamps each channel immediately on creation
pixel::pixel(int r_val, int g_val, int b_val)
    : r(clamp(r_val)), g(clamp(g_val)), b(clamp(b_val)) {}

int  pixel::get_r() const { return r; }
int  pixel::get_g() const { return g; }
int  pixel::get_b() const { return b; }

// All three channels set at once; each is clamped to [0,255]
void pixel::set_rgb(int r_val, int g_val, int b_val) {
    r = clamp(r_val);
    g = clamp(g_val);
    b = clamp(b_val);
}

// Static: belongs to the class, not any object — called as pixel::clamp(val)
int pixel::clamp(int val) {
    if (val < 0)   return 0;
    if (val > 255) return 255;
    return val;
}

// Brightness = average of the three channels
// Maps that average to one of 9 ASCII characters (dark → bright)
char pixel::to_ascii() const {
    int br = (r + g + b) / 3;
    if (br < 32)  return ' ';
    if (br < 64)  return '.';
    if (br < 96)  return ':';
    if (br < 128) return '-';
    if (br < 160) return '=';
    if (br < 192) return '+';
    if (br < 224) return '*';
    if (br < 240) return '#';
    return '@';
}

// operator+ — blends two pixels; each channel is clamped so it can't exceed 255
pixel pixel::operator+(const pixel& other) const {
    return pixel(clamp(r + other.r),
                 clamp(g + other.g),
                 clamp(b + other.b));
}

// operator<< — prints the pixel's ASCII character to any output stream
std::ostream& operator<<(std::ostream& os, const pixel& p) {
    os << p.to_ascii();
    return os;
}
