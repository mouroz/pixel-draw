#pragma once

#include "algorithms/clipping/types.hpp"

namespace cohen_sutherland_detail {
    constexpr int inside = 0;
    constexpr int left = 1;
    constexpr int right = 2;
    constexpr int bottom = 4;
    constexpr int top = 8;

    inline int compute_out_code(int x, int y, const clippingWindow& window) {
        int code = inside;

        if (x < window.xmin) {
            code |= left;
        } else if (x > window.xmax) {
            code |= right;
        }

        if (y < window.ymin) {
            code |= bottom;
        } else if (y > window.ymax) {
            code |= top;
        }

        return code;
    }
}

inline clippedLine clip_line_cohen_sutherland(
    int x1,
    int y1,
    int x2,
    int y2,
    const clippingWindow& window
) {
    int outcode1 = cohen_sutherland_detail::compute_out_code(x1, y1, window);
    int outcode2 = cohen_sutherland_detail::compute_out_code(x2, y2, window);

    while (true) {
        if ((outcode1 | outcode2) == 0) {
            return {true, x1, y1, x2, y2};
        }

        if ((outcode1 & outcode2) != 0) {
            return {};
        }

        const int outcode_out = (outcode1 != 0) ? outcode1 : outcode2;

        double x = 0.0;
        double y = 0.0;

        if ((outcode_out & cohen_sutherland_detail::top) != 0) {
            x = x1 + (x2 - x1) * (static_cast<double>(window.ymax - y1) / static_cast<double>(y2 - y1));
            y = window.ymax;
        } else if ((outcode_out & cohen_sutherland_detail::bottom) != 0) {
            x = x1 + (x2 - x1) * (static_cast<double>(window.ymin - y1) / static_cast<double>(y2 - y1));
            y = window.ymin;
        } else if ((outcode_out & cohen_sutherland_detail::right) != 0) {
            y = y1 + (y2 - y1) * (static_cast<double>(window.xmax - x1) / static_cast<double>(x2 - x1));
            x = window.xmax;
        } else {
            y = y1 + (y2 - y1) * (static_cast<double>(window.xmin - x1) / static_cast<double>(x2 - x1));
            x = window.xmin;
        }

        if (outcode_out == outcode1) {
            x1 = static_cast<int>(x);
            y1 = static_cast<int>(y);
            outcode1 = cohen_sutherland_detail::compute_out_code(x1, y1, window);
        } else {
            x2 = static_cast<int>(x);
            y2 = static_cast<int>(y);
            outcode2 = cohen_sutherland_detail::compute_out_code(x2, y2, window);
        }
    }
}
