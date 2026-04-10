#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <algorithm>

#include "screen_buffer.hpp"
#include "rgba.hpp"
#include "shapes/circle.hpp"
#include "shapes/line.hpp"
#include "transform2D.hpp"

struct selectedShapes {
    std::vector<line*> lines;
    std::vector<circle*> circles;

    selectedShapes() { }

    void select_new_shapes(
        int xmin, int ymin, 
        int xmax, int ymax, 
        std::vector<line>& global_lines,
        std::vector<circle>& global_circles
    ) {
        return_colors_to_black();
        lines.clear();
        circles.clear();

        for (auto& line : global_lines) {
            int line_xmax = std::max(line.p1_world.x, line.p2_world.x);
            int line_xmin = std::min(line.p1_world.x, line.p2_world.x);
            int line_ymax = std::max(line.p1_world.y, line.p2_world.y);
            int line_ymin = std::min(line.p1_world.y, line.p2_world.y);

            bool flag = (line_xmax > xmax || line_xmin < xmin || 
                line_ymax > ymax || line_ymin < ymin);

            if (!flag) {
                line.color = colors::RED;
                lines.push_back(&line);
            }
        }

        for (auto& circle : global_circles) {
            int radius = circle.r_world;
            int circle_xmax = circle.p_world.x + radius;
            int circle_xmin = circle.p_world.x - radius;
            int circle_ymax = circle.p_world.y + radius;
            int circle_ymin = circle.p_world.y - radius;

            bool flag = (circle_xmax > xmax || circle_xmin < xmin || 
                circle_ymax > ymax || circle_ymin < ymin);

            if (!flag) {
                circle.color = colors::RED;
                circles.push_back(&circle);
            }
        }
    }


    void apply_delta_transforms(DeltaTransform2D& t) {
        for (const auto& line : lines) {
            line->updateDeltaTransform(t);
        }

        for (const auto& circle : circles) {
            circle->updateDeltaTransform(t);
        }

    }

    void return_colors_to_black() {
        for (const auto& line : lines) {
            line->color = colors::BLACK;
        }

        for (const auto& circle : circles) {
            circle->color = colors::BLACK;
        }
    }
};



// Temporary square for selections. Since it must not be stored, transforms are not used
// Vertexes are not checked against being out of bounds
inline void paint_selection_box(
    pixelBufferRGBA& buffer, 
    int x1, 
    int y1, 
    int x2, 
    int y2, 
    const RGBA color
) {
    int min_x = std::min(x1, x2);
    int max_x = std::max(x1, x2);
    int min_y = std::min(y1, y2);
    int max_y = std::max(y1, y2);

    // top and bottom
    for (int x = min_x; x <= max_x; ++x) {
        buffer.paint(x, min_y, color);
        buffer.paint(x, max_y, color); 
    }

    // left and right
    for (int y = min_y + 1; y < max_y; ++y) {
        buffer.paint(min_x, y, color); 
        buffer.paint(max_x, y, color); 
    }

}
