#include <vector>
#include <cstdint>
#include <cstddef>
#include <random>

#include "algorithms/clipping/cohen_sutherland.hpp"
#include "algorithms/clipping/liang_barsky.hpp"
#include "algorithms/circle/bresenham.hpp"
#include "algorithms/line/bresenham.hpp"
#include "algorithms/line/dda.hpp"
#include "screen_buffer.hpp"
#include "enum_algorithm_selection.hpp"
#include "enum_tool.hpp"
#include "shapes/circle.hpp"
#include "shapes/line.hpp"
#include "canvas_manager.hpp"



void clear_pixel_buffer(pixelBufferRGBA& buffer) {
    for (int i = 0; i < buffer.size(); i++) {
        buffer[i] = 255;
    }
}

void get_random_pixel_buffer(pixelBufferRGBA& buffer) {
    for (int y = 0; y < buffer.height; y++) {
        for (int x = 0; x < buffer.width; x++) {
            int i = (y * buffer.width + x) * 4;
            buffer[i + 0] = rand() % 256;
            buffer[i + 1] = rand() % 256;
            buffer[i + 2] = rand() % 256;
            buffer[i + 3] = 255;
        }
    }
}


canvasManager::canvasManager(int w, int h) : buffer(w, h) {
    selected_pixels.reserve(16);
    clear_pixel_buffer(buffer);
}


// Raw inputs
void canvasManager::non_canvas_mouse_click() {
    switch (current_tool) {
        case tool::Line:
            non_canvas_mouse_click_line_tool();
            break;
        case tool::Circle:
            non_canvas_mouse_click_circle_tool();
            break;
        case tool::Selection:
            non_canvas_mouse_click_selection_tool();
            break;
        case tool::Window:
            non_canvas_mouse_click_window_tool();
        // case tool::Polygon:
        //     non_canvas_mouse_click_polygon_tool();
        //     break;
        default:
            break;
    }
}


void canvasManager::canvas_mouse_click_event(int local_x, int local_y) {
    if (bound_window) {
        boundWindowSquare.reset();
        bound_window = false;
        redraw_shapes();
    }
    if (current_window == currentHeadbarWindow::ToolsButtons) {
        switch (current_tool) {
            case tool::Line:
                canvas_mouse_click_line_tool(local_x, local_y);
                break;
            case tool::Circle:
                canvas_mouse_click_circle_tool(local_x, local_y);
                break;
            case tool::Selection:
                canvas_mouse_click_selection_tool(local_x, local_y);
                break;
            case tool::Window:
                canvas_mouse_click_window_tool(local_x, local_y);
                break;
            // case tool::Polygon:
            //     canvas_mouse_click_polygon_tool(local_x, local_y);
            //     break;
            default:
                break;
        }
    }
    
  
}

void canvasManager::canvas_mouse_hover_event(int local_x, int local_y) {
    switch (current_tool) {
        case tool::Line:
            canvas_mouse_hover_line_tool(local_x, local_y);
            break;
        case tool::Circle:
            canvas_mouse_hover_circle_tool(local_x, local_y);
            break;
        case tool::Selection:
            canvas_mouse_hover_selection_tool(local_x, local_y);
            break;
        case tool::Window:
            canvas_mouse_hover_window_tool(local_x, local_y);
            break;
        default:
            break;
    }
}

void canvasManager::escape_key_event() {
    if (current_window == currentHeadbarWindow::SelectionSubmit) {
        selected_shapes.return_colors_to_black();
        current_window = currentHeadbarWindow::ToolsButtons;
        selectionSquare.reset();
        redraw_shapes();
        return;
    }

    switch (current_tool) {
        case tool::Line:
            escape_key_line_tool();
            break;
        case tool::Circle:
            escape_key_circle_tool();
            break;
        case tool::Selection:
            escape_key_selection_tool();
            break;
        case tool::Window:
            escape_key_window_tool();
            break;
        default:
            break;
    }
}


// Draw
bool canvasManager::consume_dirty_shapes() {
    bool flag = false;
    if (dirty_shapes) {
        flag = true;
        dirty_shapes = false;
    }
    return flag;
}

void canvasManager::redraw_shapes() {
    clear_pixel_buffer(buffer);

    for (const auto& line : lines) {
        int x1 = line.p1_world.x;
        int y1 = line.p1_world.y;
        int x2 = line.p2_world.x;
        int y2 = line.p2_world.y;
        bool visible = true;

        if (bound_window && boundWindowSquare) {
            clippingWindow window {
                std::min(boundWindowSquare->p1_world.x, boundWindowSquare->p2_world.x),
                std::min(boundWindowSquare->p1_world.y, boundWindowSquare->p2_world.y),
                std::max(boundWindowSquare->p1_world.x, boundWindowSquare->p2_world.x),
                std::max(boundWindowSquare->p1_world.y, boundWindowSquare->p2_world.y)
            };

            clippedLine clipped;
            if (current_bounds_line_algorithm == lineBoundWindowAlgorithm::Liang_Barsky) {
                clipped = clip_line_liang_barsky(x1, y1, x2, y2, window);
            } else {
                clipped = clip_line_cohen_sutherland(x1, y1, x2, y2, window);
            }

            visible = clipped.visible;
            if (visible) {
                x1 = clipped.x1;
                y1 = clipped.y1;
                x2 = clipped.x2;
                y2 = clipped.y2;
            }
        }

        if (!visible) {
            continue;
        }

        if (line.algorithm == lineAlgorithm::Bresenham) {
            draw_line_bresenham(buffer, x1, y1, x2, y2, line.color);
        } else if (line.algorithm == lineAlgorithm::DDA) {
            draw_line_dda(buffer, x1, y1, x2, y2, line.color);
        }
    }

    for (const auto& circle : circles) {
        if (circle.algorithm == circleAlgorithm::Bresenham) {
            draw_circle_bresenham(
                buffer,
                circle.p_world.x,
                circle.p_world.y,
                circle.r_world,
                circle.color
            );
        }
    }

    if (selectionSquare)
        selectionSquare->paint(
            buffer, canvasManager::selectionBoxColor
        );
    
    if (boundWindowSquare && (bound_window || (current_tool == tool::Window && is_tool_active)))
        boundWindowSquare->paint(
            buffer, canvasManager::boundingWindowColor
        );

    dirty_shapes = true;
}

void canvasManager::clear_buffer() {
    clear_pixel_buffer(buffer);
}

void canvasManager::set_tool(tool new_tool) {
    if (current_window == currentHeadbarWindow::SelectionSubmit || current_tool == tool::Selection) {
        selected_shapes.return_colors_to_black();
    }

    current_tool = new_tool;
    current_window = currentHeadbarWindow::ToolsButtons;

    selected_pixels.clear();
    is_tool_active = false;
    selectionSquare.reset();

    if (!bound_window) {
        boundWindowSquare.reset();
    }

    redraw_shapes();
}
