#pragma once

#include "rgba.hpp"
#include "screen_buffer.hpp"

inline void paint_pixel_if_in_bounds(
    pixelBufferRGBA& buffer,
    int x,
    int y,
    const RGBA color = colors::BLACK
) {
    if (x >= 0 && y >= 0 && x < buffer.width && y < buffer.height) {
        buffer.paint(x, y, color);
    }
}
