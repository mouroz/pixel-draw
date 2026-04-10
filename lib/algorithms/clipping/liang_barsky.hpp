#pragma once

#include <algorithm>

#include "algorithms/clipping/types.hpp"

inline clippedLine clip_line_liang_barsky(
    int x1,
    int y1,
    int x2,
    int y2,
    const clippingWindow& window
) {
    const double dx = static_cast<double>(x2 - x1);
    const double dy = static_cast<double>(y2 - y1);

    const double p[4] = {-dx, dx, -dy, dy};
    const double q[4] = {
        static_cast<double>(x1 - window.xmin),
        static_cast<double>(window.xmax - x1),
        static_cast<double>(y1 - window.ymin),
        static_cast<double>(window.ymax - y1)
    };

    double u1 = 0.0;
    double u2 = 1.0;

    for (int i = 0; i < 4; ++i) {
        if (p[i] == 0.0) {
            if (q[i] < 0.0) {
                return {};
            }
            continue;
        }

        const double u = q[i] / p[i];

        if (p[i] < 0.0) {
            u1 = std::max(u1, u);
        } else {
            u2 = std::min(u2, u);
        }

        if (u1 > u2) {
            return {};
        }
    }

    return {
        true,
        static_cast<int>(x1 + u1 * dx),
        static_cast<int>(y1 + u1 * dy),
        static_cast<int>(x1 + u2 * dx),
        static_cast<int>(y1 + u2 * dy)
    };
}
