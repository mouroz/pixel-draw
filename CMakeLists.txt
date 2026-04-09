cmake_minimum_required(VERSION 3.16)
project(PixelEditor)

set(CMAKE_CXX_STANDARD 17)

option(BUILD_STATIC "Build statically linked executable" OFF)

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

target_link_libraries(imgui PUBLIC SDL2::SDL2)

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
    ${LIB_DIR}/shapes
    ${CMAKE_SOURCE_DIR}/external/glm
)


# -------------------------
# Platform-specific linking
# -------------------------
if(WIN32)

    target_link_libraries(app
        imgui
        SDL2::SDL2
        opengl32
        winmm
        imm32
        version
    )

    if(BUILD_STATIC)
        target_link_options(app PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
        )
    else()

        add_custom_command(TARGET app POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL2::SDL2>
            $<TARGET_FILE_DIR:app>
        )
    endif()

else() 
    target_link_libraries(app PRIVATE
        imgui
        SDL2::SDL2
        GL
    )

    if(BUILD_STATIC) #Likely to fail
        target_link_options(app PRIVATE -static)
    endif()

endif()

