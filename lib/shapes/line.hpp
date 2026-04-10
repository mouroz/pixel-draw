#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "transform2D.hpp"
#include "enum_algorithm_selection.hpp"
#include "rgba.hpp"

enum lineCenteringOptions {
    Center,
    V1,
    V2
};

struct line {
    private:
    Transform2D transform;
    inline glm::vec2 to_canvas_p1() const { 
        return round_transform_point(transform_point(transform, p1_local)); 
    }
    inline glm::vec2 to_canvas_p2() const { 
        return round_transform_point(transform_point(transform, p2_local)); 
    }

    public:
    // Geometry stored in local space, centered on (0,0)
    glm::vec2 p1_local {0.0f, 0.0f};
    glm::vec2 p2_local {0.0f, 0.0f};
    
    // Actual geometry on pixel grid
    glm::ivec2 p1_world {0.0, 0.0};
    glm::ivec2 p2_world {0.0, 0.0};

    RGBA color = colors::BLACK;
    
    lineAlgorithm algorithm = lineAlgorithm::Bresenham;

    line() = default;

    line(int x1, int y1, int x2, int y2,
        lineAlgorithm algo = lineAlgorithm::Bresenham,
        lineCenteringOptions center_op = lineCenteringOptions::Center
        ) : algorithm(algo)
    {
        
        float cx = 0, cy = 0;
        switch(center_op) {
            case (lineCenteringOptions::Center):
                cx = (x1 + x2) * 0.5f;
                cy = (y1 + y2) * 0.5f;
                break;

            case (lineCenteringOptions::V1):
                cx = x1;
                cy = y1;
                break;

            case (lineCenteringOptions::V2):
                cx = x2;
                cy = y2;
                break;
        }


        transform.set_translation(cx, cy);

        p1_local = {x1 - cx, y1 - cy};
        p2_local = {x2 - cx, y2 - cy};

        p1_world = to_canvas_p1();
        p2_world = to_canvas_p2();
    }

    void updateDeltaTransform(DeltaTransform2D& t) {
        transform.accept_delta_transform(t);
        p1_world = to_canvas_p1();
        p2_world = to_canvas_p2();
    }


};


