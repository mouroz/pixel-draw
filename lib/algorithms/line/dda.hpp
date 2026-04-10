#pragma once

#include <algorithm>
#include <cmath>

#include "algorithms/common/pixel.hpp"

inline void draw_line_dda(
    pixelBufferRGBA& buffer,
    int x1,
    int y1,
    int x2,
    int y2,
    const RGBA color = colors::BLACK
) {
    const int dx = x2 - x1;
    const int dy = y2 - y1;
    const int steps = std::max(std::abs(dx), std::abs(dy));

    if (steps == 0) {
        paint_pixel_if_in_bounds(buffer, x1, y1, color);
        return;
    }

    const float x_inc = static_cast<float>(dx) / static_cast<float>(steps);
    const float y_inc = static_cast<float>(dy) / static_cast<float>(steps);

    float x = static_cast<float>(x1);
    float y = static_cast<float>(y1);

    for (int i = 0; i <= steps; ++i) {
        paint_pixel_if_in_bounds(
            buffer,
            static_cast<int>(std::lround(x)),
            static_cast<int>(std::lround(y)),
            color
        );
        x += x_inc;
        y += y_inc;
    }
}
