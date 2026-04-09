#include <vector>
#include <cstdint>
#include <cstddef>
#include <random>

#include "screen_buffer.hpp"
#include "enum_algorithm_selection.hpp"
#include "enum_tool.hpp"
#include "shapes.hpp"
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
        case tool::Polygon:
            non_canvas_mouse_click_polygon_tool();
            break;
        default:
            break;
    }
}


void canvasManager::canvas_mouse_click_event(int local_x, int local_y) {
    switch (current_tool) {
        case tool::Line:
            canvas_mouse_click_line_tool(local_x, local_y);
            break;
        case tool::Circle:
            canvas_mouse_click_circle_tool(local_x, local_y);
            break;
        case tool::Polygon:
            canvas_mouse_click_polygon_tool(local_x, local_y);
            break;
        default:
            break;
    }
}

void canvasManager::escape_key_event() {
    if (current_tool == tool::Polygon) {
        escape_key_polygon_tool();
    }
}


// Draw
bool canvasManager::consume_redrawn() {
    bool flag = false;
    if (redrawn) {
        flag = true;
        redrawn = false;
    }
    return flag;
}

void canvasManager::redraw() {
    clear_pixel_buffer(buffer);

    for (const auto& line : lines) {
        if (current_line_algorithm == lineAlgorithm::Bresenham) {
            // draw_line_bresenham(buffer, line.x1, line.y1, line.x2, line.y2);
        } else if (current_line_algorithm == lineAlgorithm::DDA) {
            // draw_line_dda(buffer, line.x1, line.y1, line.x2, line.y2);
        }
    }

    for (const auto& circle : circles) {
        if (current_circle_algorithm == circleAlgorithm::Bresenham) {
            // draw_circle_bresenham(buffer, circle.x, circle.y, circle.r);
        }
    }

    for (const auto& poly : polygons) {
        for (size_t i = 0; i < poly.vertices.size(); i++) {
            const auto& v1 = poly.vertices[i];
            const auto& v2 = poly.vertices[(i + 1) % poly.vertices.size()];
            if (current_line_algorithm == lineAlgorithm::Bresenham) {
                // draw_line_bresenham(buffer, v1.first, v1.second, v2.first, v2.second);
            } else if (current_line_algorithm == lineAlgorithm::DDA) {
                // draw_line_dda(buffer, v1.first, v1.second, v2.first, v2.second);
            }
        }
    }

}

void canvasManager::clear_buffer() {
    clear_pixel_buffer(buffer); //set as all white
}



