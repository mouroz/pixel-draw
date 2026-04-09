#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <GL/gl.h>
#include <iostream>
#include <csignal>


#include "imgui.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_opengl3.h"

#include "opengl_utils.hpp"
#include "screen_buffer.hpp"
#include "canvas_manager.hpp"
#include "enum_algorithm_selection.hpp"
#include "enum_tool.hpp"

void draw_pixel_canvas(canvasManager& canvas, const GLuint texture) {
    ImVec2 avail = ImGui::GetContentRegionAvail();

    const int width = canvas.buffer.width; 
    const int height = canvas.buffer.height;

    // Zoom to fit canvas in available space, while maintaining pixel aspect ratio
    float zoom_x = avail.x / width;
    float zoom_y = avail.y / height;

    float zoom = std::floor(std::min(zoom_x, zoom_y));
    if (zoom < 1.0f) zoom = 1.0f;
    
    ImVec2 canvas_size = ImVec2(width * zoom, height * zoom);



    // Offset canvas to center
    ImVec2 cursor = ImGui::GetCursorPos();
    ImVec2 offset;

    offset.x = (avail.x - canvas_size.x) * 0.5f;
    offset.y = (avail.y - canvas_size.y) * 0.5f;

    if (offset.x > 0) ImGui::SetCursorPosX(cursor.x + offset.x);
    if (offset.y > 0) ImGui::SetCursorPosY(cursor.y + offset.y);

    ImGui::Image(
        (ImTextureID)(intptr_t)texture,
        ImVec2(width * zoom, height * zoom)
    );

    bool hovered = ImGui::IsItemHovered();
    bool held = ImGui::IsMouseClicked(ImGuiMouseButton_Left);

    ImVec2 p0 = ImGui::GetItemRectMin();
    ImVec2 p1 = ImGui::GetItemRectMax();
    ImVec2 mouse = ImGui::GetIO().MousePos;

    ImDrawList* draw_list = ImGui::GetWindowDrawList();


    float pixel_w = zoom;
    float pixel_h = zoom;

    for (int x = 0; x <= width; x++) { // vertical lines
        float xpos = p0.x + (x * pixel_w);
        xpos = std::floor(xpos); 

        draw_list->AddLine(
            ImVec2(xpos, p0.y),
            ImVec2(xpos, p1.y),
            IM_COL32(0, 0, 0, 100)
        );
    }

    for (int y = 0; y <= height; y++) { // horizontal lines
        float ypos = p0.y + (y * pixel_h);
        ypos = std::floor(ypos); 

        draw_list->AddLine(
            ImVec2(p0.x, ypos),
            ImVec2(p1.x, ypos),
            IM_COL32(0, 0, 0, 100)
        );
    }


    if (hovered) {
        ImVec2 mouse = ImGui::GetMousePos();

        float local_x = mouse.x - p0.x;
        float local_y = mouse.y - p0.y;

        int pixel_x = (int)(local_x / zoom);
        int pixel_y = (int)(local_y / zoom);

        if (pixel_x >= 0 && pixel_x < width &&
            pixel_y >= 0 && pixel_y < height) {

            if (held) {
                canvas.canvas_mouse_click_event(pixel_x, pixel_y);
                std::cout << "clock" << std::endl;
            }
            float x0 = std::floor(p0.x + pixel_x * zoom);
            float y0 = std::floor(p0.y + pixel_y * zoom);

            draw_list->AddRectFilled(
                ImVec2(x0, y0),
                ImVec2(x0 + zoom, y0 + zoom),
                IM_COL32(0, 0, 0, 90)
            );
        }
    }

}

void draw_main_header(canvasManager& canvas) {
     if (ImGui::BeginTable("buttons", 4, ImGuiTableFlags_SizingStretchSame)) {
        ImVec2 size = ImVec2(-FLT_MIN, 0);

        ImGui::TableNextColumn();
        { // Line Button
            bool selected = (canvas.current_tool == tool::Line);
            if (selected) 
                ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
            
            if (ImGui::Button("Line", size))  ImGui::OpenPopup("line_popup");

            if (selected) ImGui::PopStyleColor();
            

            if (ImGui::BeginPopup("line_popup")) { 
                auto algorithm = canvas.current_line_algorithm;

                bool condition = (algorithm == lineAlgorithm::DDA && selected);
                if (ImGui::MenuItem("DDA", nullptr, condition, true)) {
                    canvas.current_line_algorithm = lineAlgorithm::DDA;
                    canvas.current_tool = tool::Line; 
                }
                
                condition = (algorithm == lineAlgorithm::Bresenham && selected);
                if (ImGui::MenuItem("Bresenham", nullptr, condition, true)) {
                    canvas.current_line_algorithm = lineAlgorithm::Bresenham;
                    canvas.current_tool = tool::Line; 
                }

                
                ImGui::EndPopup(); 
            }
        }

        ImGui::TableNextColumn();
        { // Circle Button
            bool selected = (canvas.current_tool == tool::Circle);
            if (selected) 
                ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
            
            if (ImGui::Button("Circle", size))  ImGui::OpenPopup("circle_popup");

            if (selected) ImGui::PopStyleColor();
            

            if (ImGui::BeginPopup("circle_popup")) { 
                auto algorithm = canvas.current_circle_algorithm;

                bool condition = (algorithm == circleAlgorithm::Bresenham && selected);
                if (ImGui::MenuItem("DDA", nullptr, condition, true)) {
                    canvas.current_circle_algorithm = circleAlgorithm::Bresenham;
                    canvas.current_tool = tool::Circle; 
                }
                
                ImGui::EndPopup(); 
            }
        }

        ImGui::TableNextColumn();
        { // Polygon
            bool selected = (canvas.current_tool == tool::Polygon);
            if (selected) 
                ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
            
            if (ImGui::Button("Polygon", size))  ImGui::OpenPopup("polygon_popup");

            if (selected) ImGui::PopStyleColor();
            

            if (ImGui::BeginPopup("polygon_popup")) { 
                auto algorithm = canvas.current_polygon_algorithm;

                bool condition = (algorithm == polygonAlgorithm::Bresenham && selected);
                if (ImGui::MenuItem("DDA", nullptr, condition, true)) {
                    canvas.current_polygon_algorithm = polygonAlgorithm::Bresenham;
                    canvas.current_tool = tool::Polygon; 
                }
                
                ImGui::EndPopup(); 
            }
        }

        ImGui::TableNextColumn();
        {
            if (ImGui::Button("Selection", size)) {
                canvas.current_tool = tool::Selection;
            }
        }

        ImGui::EndTable();
    }
}

void draw_selection_header(canvasManager& canvas) {
    if (ImGui::BeginTable("transform_header", 4, ImGuiTableFlags_SizingStretchSame)) {
        // Example state
        static float tx = 0.0f, ty = 0.0f;
        static float rotation = 0.0f;
        static bool reflect_x = false;
        static bool reflect_y = false;

        ImGui::TableNextRow();

        // 🔹 Column 1 — Translate
        ImGui::TableNextColumn();
        {
            ImGui::Text("Translate");

            ImGui::PushItemWidth(-FLT_MIN);

            ImGui::Text("X:");
            ImGui::SameLine();
            ImGui::InputFloat("##tx", &tx);

            ImGui::Text("Y:");
            ImGui::SameLine();
            ImGui::InputFloat("##ty", &ty);

            ImGui::PopItemWidth();
        }

        // 🔹 Column 2 — Rotate
        ImGui::TableNextColumn();
        {
            ImGui::Text("Rotate Degrees");

            ImGui::PushItemWidth(-FLT_MIN);
            ImGui::InputFloat("##rot", &rotation);
            ImGui::PopItemWidth();
        }

        // 🔹 Column 3 — Reflect
        ImGui::TableNextColumn();
        {
            ImGui::Text("Reflect");

            ImGui::Checkbox("X", &reflect_x);
            ImGui::Checkbox("Y", &reflect_y);
        }

        // 🔹 Column 4 — Actions
        ImGui::TableNextColumn();
        {
            ImGui::Text("Actions");

            ImVec2 size = ImVec2(-FLT_MIN, 0);

            if (ImGui::Button("Submit", size)) {
                // apply transformation
            }

            if (ImGui::Button("Cancel", size)) {
                // reset / exit mode
            }
        }

        ImGui::EndTable();
    }
}

volatile bool running = true;

void handle_sigint(int) {

}


int main() {
    // signal(SIGINT, handle_sigint);
    SDL_Init(SDL_INIT_VIDEO);
    IMGUI_CHECKVERSION(); // ensure valid ImGui deployment
    
    SDL_Window* window = SDL_CreateWindow(
        "Drawing with OpenGL and ImGui", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, // opens screen on center of DE 
        800, 600, // window size
        SDL_WINDOW_OPENGL // tell opengl will be used
    );


    SDL_GLContext gl_context = SDL_GL_CreateContext(window); // attach OpenGL context to window
    ImGui::CreateContext(); 

    ImGui_ImplSDL2_InitForOpenGL(window, gl_context); // SDL2 for ImGui window/input handling
    ImGui_ImplOpenGL3_Init("#version 130"); // OpenGL 3.0+ with GLSL 130 for ImGui rendering


    int W = 64, H = 64;
    auto canvas = canvasManager(W, H);
    auto texture = create_empty_texture(W, H);
    update_opengl_texture(texture, canvas.buffer);

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL2_ProcessEvent(&e); // get events from SDL
            if (e.type == SDL_QUIT) {
                goto end;
            }
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

        ImGui::Begin("Main",
            nullptr,
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse
        );

        if (ImGui::BeginTable("layout", 1, ImGuiTableFlags_SizingStretchSame)) {
            ImGui::TableNextRow(ImGuiTableRowFlags_None, 1.0f);
            ImGui::TableNextColumn();  
            {
                if (canvas.current_tool == tool::Selection) draw_selection_header(canvas);
                else draw_main_header(canvas);
            }


            ImGui::TableNextRow(); // right
            ImGui::TableNextColumn();  
            {   
                if (canvas.consume_redrawn()) 
                    update_opengl_texture(texture, canvas.buffer);

                draw_pixel_canvas(canvas, texture);
            }
            ImGui::EndTable();
        }

 
        ImGui::End();

        ImGui::Render();
        glClear(GL_COLOR_BUFFER_BIT); //clear openGL framebuffer before drawing new frame
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); //render ImGui w/ OpenGL

        SDL_GL_SwapWindow(window);
    }

    end: 

    glDeleteTextures(1, &texture);
    return 0;
}