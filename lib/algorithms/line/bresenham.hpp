#pragma once

#include <cmath>

#include "algorithms/common/pixel.hpp"

inline void draw_line_bresenham(
    pixelBufferRGBA& buffer,
    int x1,
    int y1,
    int x2,
    int y2,
    const RGBA color = colors::BLACK
) {
    int x = x1;
    int y = y1;
    const int dx = std::abs(x2 - x1);
    const int sx = (x1 < x2) ? 1 : -1;
    const int dy = -std::abs(y2 - y1);
    const int sy = (y1 < y2) ? 1 : -1;
    int err = dx + dy;

    while (true) {
        paint_pixel_if_in_bounds(buffer, x, y, color);

        if (x == x2 && y == y2) {
            break;
        }

        const int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y += sy;
        }
    }
}
