#pragma once

#include <algorithm>
#include <cmath>
#include <vector>
#include <glm/glm.hpp>

#include "transform2D.hpp"
#include "enum_algorithm_selection.hpp"
#include "rgba.hpp"

struct circle {
    private:
    CircleTransform2D transform; 

    inline glm::ivec2 raster_world_center() const {
        return round_transform_point(transform_point(transform, {0.0f, 0.0f}));
    }

    inline int raster_world_radius_uniform() const {
        return static_cast<int>(std::lround(transform.radius_uniform()));
    }

    public:

    float r = 1.0f;
    glm::ivec2 p_world = {0, 0};
    float r_world = 1.0f;
    RGBA color = colors::BLACK;

    circleAlgorithm algorithm = circleAlgorithm::Bresenham;

    circle() = default;

    circle(int x, int y, int radius,
           circleAlgorithm algo = circleAlgorithm::Bresenham)
        : r(static_cast<float>(std::max(1, radius))), algorithm(algo)
    {
        transform.set_translation(static_cast<float>(x), static_cast<float>(y));
        p_world = raster_world_center();
        r_world = static_cast<float>(std::max(1, radius));
    }

    void updateDeltaTransform(DeltaTransform2D& t) {
        transform.accept_delta_transform(t);
        p_world = raster_world_center();
        r_world = raster_world_radius_uniform();
    }

 
};
