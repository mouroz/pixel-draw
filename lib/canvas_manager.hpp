#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>
#include <utility>

#include <GL/gl.h>

#include "opengl_utils.hpp"
#include "screen_buffer.hpp"
#include "enum_algorithm_selection.hpp"
#include "enum_tool.hpp"
#include "shapes.hpp"

void clear_pixel_buffer(pixelBufferRGBA& buffer);
void get_random_pixel_buffer(pixelBufferRGBA& buffer);

class canvasManager {
private:
    std::vector<line> lines;
    std::vector<circle> circles;
    std::vector<polygon> polygons;

    std::vector<std::pair<int, int>> selected_pixels;
    bool is_drawing = false;
    
    bool redrawn = false;


    void clear_buffer();
    void redraw();

    // Tool-specific handlers
    void canvas_mouse_click_line_tool(int x, int y);
    void canvas_mouse_hover_line_tool(int x, int y);
    void non_canvas_mouse_click_line_tool();

    void canvas_mouse_click_circle_tool(int x, int y);
    void canvas_mouse_hover_circle_tool(int x, int y);
    void non_canvas_mouse_click_circle_tool();

    void canvas_mouse_click_polygon_tool(int x, int y);
    void canvas_mouse_hover_polygon_tool(int x, int y);
    void escape_key_polygon_tool();
    void non_canvas_mouse_click_polygon_tool();

public:
    pixelBufferRGBA buffer;

    lineAlgorithm current_line_algorithm = lineAlgorithm::Bresenham;
    circleAlgorithm current_circle_algorithm = circleAlgorithm::Bresenham;
    polygonAlgorithm current_polygon_algorithm = polygonAlgorithm::Bresenham;
    tool current_tool = tool::None;
    
    canvasManager(int w, int h);
    ~canvasManager() {}

    // Input events
    void non_canvas_mouse_click();
    void canvas_mouse_click_event(int local_x, int local_y);
    void canvas_mouse_hover_event(int local_x, int local_y);
    void escape_key_event();
    bool consume_redrawn();

    // Getters and Setters for interfaces that can't access variables directly
    void set_current_tool(tool t) { current_tool = t; }
    void set_current_line_algorithm(lineAlgorithm a) { current_line_algorithm = a; }
    void set_current_circle_algorithm(circleAlgorithm a) { current_circle_algorithm = a; }
    void set_current_polygon_algorithm(polygonAlgorithm a) { current_polygon_algorithm = a; }

    void get_current_tool(tool& t) const { t = current_tool; }
    void get_current_line_algorithm(lineAlgorithm& a) const { a = current_line_algorithm; }
    void get_current_circle_algorithm(circleAlgorithm& a) const { a = current_circle_algorithm; }
    void get_current_polygon_algorithm(polygonAlgorithm& a) const { a = current_polygon_algorithm; }
    
};
