#include "algorithms/circle/bresenham.hpp"
#include "algorithms/line/bresenham.hpp"
#include "algorithms/line/dda.hpp"
#include "canvas_manager.hpp"
#include <cmath>
#include <iostream>

// Line
void canvasManager::canvas_mouse_click_line_tool(int x, int y) {
    if (!is_tool_active) {
        is_tool_active = true;
        selected_pixels.push_back({x, y});

    } else {

        auto v1 = selected_pixels.back();
        lines.push_back({v1.first, v1.second, x, y, current_line_algorithm});
        selected_pixels.clear();
        redraw_shapes();
        is_tool_active = false;
    }        
}

void canvasManager::canvas_mouse_hover_line_tool(int x, int y) {
    if (is_tool_active) {
        redraw_shapes();
        auto v1 = selected_pixels.back();
        if (current_line_algorithm == lineAlgorithm::DDA) {
            draw_line_dda(buffer, v1.first, v1.second, x, y, selectionBoxColor);
        } else {
            draw_line_bresenham(buffer, v1.first, v1.second, x, y, selectionBoxColor);
        }
        
    }
}

void canvasManager::non_canvas_mouse_click_line_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        is_tool_active = false;
        redraw_shapes();
    }
}

void canvasManager::escape_key_line_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        is_tool_active = false;
        redraw_shapes();
    }
}



// Circle
void canvasManager::canvas_mouse_click_circle_tool(int x, int y) {
    if (!is_tool_active) {
        is_tool_active = true;
        selected_pixels.push_back({x, y});

    } else {
        auto v1 = selected_pixels.back();

        int dx = x - v1.first;
        int dy = y - v1.second;
        int radius = static_cast<int>(std::sqrt(dx * dx + dy * dy));
        
        circles.push_back({v1.first, v1.second, radius, current_circle_algorithm});
        redraw_shapes();
        selected_pixels.clear();
        is_tool_active = false;

    }        
}

void canvasManager::canvas_mouse_hover_circle_tool(int x, int y) {
    if (is_tool_active) {
        redraw_shapes();
        auto v1 = selected_pixels.back();
        
        int dx = x - v1.first;
        int dy = y - v1.second;
        int radius = static_cast<int>(std::sqrt(dx * dx + dy * dy));

        draw_circle_bresenham(buffer, v1.first, v1.second, radius, selectionBoxColor);

    }
}

void canvasManager::non_canvas_mouse_click_circle_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        is_tool_active = false;
        redraw_shapes();
    }
}

void canvasManager::escape_key_circle_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        is_tool_active = false;
        redraw_shapes();
    }
}



// Polygon
// void canvasManager::canvas_mouse_click_polygon_tool(int x, int y) {
//     if (!is_tool_active) {
//         is_tool_active = true;
//     }
//     selected_pixels.push_back({x, y}); // Use key press to finish drawing
// }

// void canvasManager::canvas_mouse_hover_polygon_tool(int x, int y) {
//     if (is_tool_active) {
//         auto v1 = selected_pixels.back();
//         for (auto it = selected_pixels.begin()+1; it == selected_pixels.end(); it++) {
//             auto v2 = *it;

//             // draw line here

//             v1 = v2;
//         }
//     }
// }

// void canvasManager::escape_key_polygon_tool() {
//     if (is_tool_active) {
//         is_tool_active = false;

//         polygon poly = {selected_pixels, current_polygon_algorithm}; 
//         polygons.push_back(poly);
//         redraw();
//     }
// }

// void canvasManager::non_canvas_mouse_click_polygon_tool() {
//     if (is_tool_active) {
//         selected_pixels.clear();
//         is_tool_active = false;
//     }
// }


// Selection

void canvasManager::canvas_mouse_click_selection_tool(int x, int y) {
    if (is_tool_active) {

        auto p = selected_pixels.back();
        int xmin = std::min(p.first, x);
        int xmax = std::max(p.first, x);
        int ymin = std::min(y, p.second);
        int ymax = std::max(y, p.second);
        
        selected_shapes.select_new_shapes(xmin, ymin, xmax, ymax, lines, circles);
        current_window = currentHeadbarWindow::SelectionSubmit;
        

        selectionSquare.reset();
        selectionSquare = square(p.first, p.second, x, y);
        redraw_shapes();
        
        selected_pixels.clear();
        is_tool_active = false;


    } else {
        is_tool_active = true;
        selected_pixels.emplace_back(x, y);
    }
}

void canvasManager::canvas_mouse_hover_selection_tool(int x, int y) {
    if (is_tool_active) {
        redraw_shapes();
        auto p = selected_pixels.back();
        selectionSquare = square(p.first, p.second, x, y);
        selectionSquare->paint(buffer, selectionBoxColor);
        
    }
}

void canvasManager::non_canvas_mouse_click_selection_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        selectionSquare.reset();
        is_tool_active = false;
        redraw_shapes();
    }
}
void canvasManager::escape_key_selection_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        selectionSquare.reset();
        is_tool_active = false;
        redraw_shapes();
    }
}


// Window

void canvasManager::canvas_mouse_click_window_tool(int x, int y) {

    if (is_tool_active) {
        bound_window = true;
        auto p = selected_pixels.back();
        boundWindowSquare = square(p.first, p.second, x, y);
        redraw_shapes();
        selected_pixels.clear();
        is_tool_active = false;

    } else {
        is_tool_active = true;
        selected_pixels.emplace_back(x, y);
    }
}

void canvasManager::canvas_mouse_hover_window_tool(int x, int y) {
    if (is_tool_active) {
        redraw_shapes();
        auto p = selected_pixels.back();
        boundWindowSquare = square(p.first, p.second, x, y);
        boundWindowSquare->paint(buffer, boundingWindowColor);
    }
}
void canvasManager::non_canvas_mouse_click_window_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        boundWindowSquare.reset();
        is_tool_active = false;
        redraw_shapes();
    }
}
void canvasManager::escape_key_window_tool() {
    if (is_tool_active) {
        selected_pixels.clear();
        boundWindowSquare.reset();
        is_tool_active = false;
        redraw_shapes();
    }
}
