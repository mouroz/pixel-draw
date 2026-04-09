#pragma once

#include <vector>
#include "enum_algorithm_selection.hpp"

struct line {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    lineAlgorithm algorithm = lineAlgorithm::Bresenham;
};

struct circle {
    int x = 0, y = 0, r = 1;
    circleAlgorithm algorithm = circleAlgorithm::Bresenham;
};

struct polygon {
    std::vector<std::pair<int, int>> vertices;
    polygonAlgorithm algorithm = polygonAlgorithm::Bresenham;
};
