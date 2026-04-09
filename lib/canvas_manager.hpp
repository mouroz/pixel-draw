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
#include "shapes/circle.hpp"
#include "shapes/line.hpp"
#include "selection.hpp"

void clear_pixel_buffer(pixelBufferRGBA& buffer);
void get_random_pixel_buffer(pixelBufferRGBA& buffer);

enum currentHeadbarWindow {
    ToolsButtons,
    SelectionSubmit
};

class canvasManager {
private:
    std::vector<line> lines;
    std::vector<circle> circles;
    std::vector<std::pair<int, int>> selected_pixels;
    selectedShapes selected_shapes;
    
    bool is_tool_active = false;
    bool dirty_shapes = false;



    void clear_buffer();
    void redraw_shapes();

    // Tool-specific handlers
    void canvas_mouse_click_line_tool(int x, int y);
    void canvas_mouse_hover_line_tool(int x, int y);
    void non_canvas_mouse_click_line_tool();
    void escape_key_line_tool();

    void canvas_mouse_click_circle_tool(int x, int y);
    void canvas_mouse_hover_circle_tool(int x, int y);
    void non_canvas_mouse_click_circle_tool();
    void escape_key_circle_tool();

    // void canvas_mouse_click_polygon_tool(int x, int y);
    // void canvas_mouse_hover_polygon_tool(int x, int y);
    // void escape_key_polygon_tool();
    // void non_canvas_mouse_click_polygon_tool();

    void canvas_mouse_click_selection_tool(int x, int y);
    void canvas_mouse_hover_selection_tool(int x, int y);
    void non_canvas_mouse_click_selection_tool();
    void escape_key_selection_tool();


    void canvas_mouse_click_window_tool(int x, int y);
    void canvas_mouse_hover_window_tool(int x, int y);
    void non_canvas_mouse_click_window_tool();
    void escape_key_window_tool();

    
public:
    pixelBufferRGBA buffer;

    lineAlgorithm current_line_algorithm = lineAlgorithm::Bresenham;
    circleAlgorithm current_circle_algorithm = circleAlgorithm::Bresenham;
    polygonAlgorithm current_polygon_algorithm = polygonAlgorithm::Bresenham;
    currentHeadbarWindow current_window = currentHeadbarWindow::ToolsButtons;
    tool current_tool = tool::None;
    
    canvasManager(int w, int h);
    ~canvasManager() {}

    // Input events
    void non_canvas_mouse_click();
    void canvas_mouse_click_event(int local_x, int local_y);
    void canvas_mouse_hover_event(int local_x, int local_y);
    void escape_key_event();
    bool consume_dirty_shapes();

};
