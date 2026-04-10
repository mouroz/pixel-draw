#pragma once

#include <algorithm>
#include <glm/glm.hpp>

#include "rgba.hpp"
#include "screen_buffer.hpp"
#include "transform2D.hpp"

struct square {
private:
    Transform2D transform;

    inline glm::ivec2 to_canvas_point(const glm::vec2& p_local) const {
        return round_transform_point(transform_point(transform, p_local));
    }

public:
    // Stored in local space around the transform origin.
    glm::vec2 p1_local {0.0f, 0.0f};
    glm::vec2 p2_local {0.0f, 0.0f};

    // Opposite world corners after applying transforms.
    glm::ivec2 p1_world {0, 0};
    glm::ivec2 p2_world {0, 0};

    RGBA color = colors::BLACK;
    
    square() = default;

    square(int x1, int y1, int x2, int y2) {
        const float cx = (x1 + x2) * 0.5f;
        const float cy = (y1 + y2) * 0.5f;

        transform.set_translation(cx, cy);

        p1_local = {x1 - cx, y1 - cy};
        p2_local = {x2 - cx, y2 - cy};

        p1_world = to_canvas_point(p1_local);
        p2_world = to_canvas_point(p2_local);
    }

    void updateDeltaTransform(DeltaTransform2D& t) {
        transform.accept_delta_transform(t);
        p1_world = to_canvas_point(p1_local);
        p2_world = to_canvas_point(p2_local);
    }

    void paint(pixelBufferRGBA& buffer, const RGBA color) const {
        const int min_x = std::min(p1_world.x, p2_world.x);
        const int max_x = std::max(p1_world.x, p2_world.x);
        const int min_y = std::min(p1_world.y, p2_world.y);
        const int max_y = std::max(p1_world.y, p2_world.y);

        for (int x = min_x; x <= max_x; ++x) {
            buffer.paint(x, min_y, color);
            buffer.paint(x, max_y, color);
        }

        for (int y = min_y + 1; y < max_y; ++y) {
            buffer.paint(min_x, y, color);
            buffer.paint(max_x, y, color);
        }
    }
};
