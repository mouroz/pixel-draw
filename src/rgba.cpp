#include "rgba.hpp"
#include "screen_buffer.hpp"

void set_buffer_pixel(pixelBufferRGBA& buffer, int x, int y, const RGBA& color) {
    int i = (y * buffer.width + x) * 4;
    buffer[i + 0] = color.r;
    buffer[i + 1] = color.g;
    buffer[i + 2] = color.b;
    buffer[i + 3] = color.a;
}