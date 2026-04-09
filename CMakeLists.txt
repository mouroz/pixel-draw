cmake_minimum_required(VERSION 3.16)
project(PixelEditor)

set(CMAKE_CXX_STANDARD 17)

set(LIB_DIR ${CMAKE_SOURCE_DIR}/lib)

# SDL2
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

# ImGui
set(IMGUI_DIR external/imgui)


add_library(imgui
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends 
)


# Main executable
add_executable(app 
    src/main.cpp
    src/opengl_utils.cpp
    src/rgba.cpp
    src/canvas_manager/canvas_manager.cpp
    src/canvas_manager/canvas_manager_tool_events.cpp
)

target_include_directories(app PRIVATE
    ${LIB_DIR}
)

target_link_libraries(imgui
    SDL2::SDL2
)


target_link_libraries(app
    imgui
    SDL2::SDL2
    GL
)