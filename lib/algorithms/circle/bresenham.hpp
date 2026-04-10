#pragma once

#include <algorithm>

#include "algorithms/common/pixel.hpp"

inline void draw_circle_bresenham(
    pixelBufferRGBA& buffer,
    int xc,
    int yc,
    int radius,
    const RGBA color = colors::BLACK
) {
    const int r = std::max(0, radius);

    auto plot_circle_points = [&](int x, int y) {
        paint_pixel_if_in_bounds(buffer, xc + x, yc + y, color);
        paint_pixel_if_in_bounds(buffer, xc - x, yc + y, color);
        paint_pixel_if_in_bounds(buffer, xc + x, yc - y, color);
        paint_pixel_if_in_bounds(buffer, xc - x, yc - y, color);
        paint_pixel_if_in_bounds(buffer, xc + y, yc + x, color);
        paint_pixel_if_in_bounds(buffer, xc - y, yc + x, color);
        paint_pixel_if_in_bounds(buffer, xc + y, yc - x, color);
        paint_pixel_if_in_bounds(buffer, xc - y, yc - x, color);
    };

    int x = 0;
    int y = r;
    int d = 3 - (2 * r);

    while (x <= y) {
        plot_circle_points(x, y);

        if (d <= 0) {
            d += (4 * x) + 6;
        } else {
            d += (4 * (x - y)) + 10;
            --y;
        }

        ++x;
    }
}
