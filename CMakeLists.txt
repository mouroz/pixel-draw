cmake_minimum_required(VERSION 3.21)
project(PixelEditor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

option(BUILD_STATIC "Build with as much static runtime linkage as the toolchain supports" OFF)
option(WINDOWS_BUNDLE_RUNTIME "Copy runtime DLLs next to the executable and into the install package on Windows" ON)
option(STATIC_MSVC_RUNTIME "Use the static MSVC runtime for easier distribution on clean Windows machines" ON)

set(LIB_DIR ${CMAKE_SOURCE_DIR}/lib)
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

if(MSVC AND STATIC_MSVC_RUNTIME)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Dependencies
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

if(NOT TARGET SDL2::SDL2)
    message(FATAL_ERROR "SDL2 was found, but target SDL2::SDL2 is not available. Prefer a config package such as vcpkg's SDL2.")
endif()

if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
    message(FATAL_ERROR "ImGui submodule not found at ${IMGUI_DIR}. Run: git submodule update --init --recursive")
endif()

if(NOT EXISTS "${CMAKE_SOURCE_DIR}/external/glm/glm/glm.hpp")
    message(FATAL_ERROR "GLM submodule not found at external/glm. Run: git submodule update --init --recursive")
endif()

# ImGui
add_library(imgui STATIC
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

target_link_libraries(imgui PUBLIC
    SDL2::SDL2
)

# Application
set(APP_SOURCES
    src/main.cpp
    src/opengl_utils.cpp
    src/rgba.cpp
    src/canvas_manager/canvas_manager.cpp
    src/canvas_manager/canvas_manager_tool_events.cpp
)

if(WIN32)
    add_executable(app WIN32 ${APP_SOURCES})
else()
    add_executable(app ${APP_SOURCES})
endif()

target_include_directories(app PRIVATE
    ${LIB_DIR}
    ${LIB_DIR}/shapes
    ${CMAKE_SOURCE_DIR}/external/glm
)

target_link_libraries(app PRIVATE
    imgui
    SDL2::SDL2
    OpenGL::GL
)

if(WIN32)
    target_link_libraries(app PRIVATE
        winmm
        imm32
        version
    )
endif()

if(BUILD_STATIC)
    if(MINGW)
        target_link_options(app PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
        )
    elseif(UNIX AND NOT APPLE)
        target_link_options(app PRIVATE -static)
    endif()
endif()

if(WIN32 AND WINDOWS_BUNDLE_RUNTIME)
    add_custom_command(TARGET app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:app>
            $<TARGET_FILE_DIR:app>
        COMMAND_EXPAND_LISTS
    )
endif()

# Install / package
install(TARGETS app
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES
    ${CMAKE_SOURCE_DIR}/README.md
    ${CMAKE_SOURCE_DIR}/LICENSE
    DESTINATION .
)

if(WIN32 AND WINDOWS_BUNDLE_RUNTIME)
    install(FILES
        $<TARGET_RUNTIME_DLLS:app>
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
endif()

set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VENDOR "PixelEditor")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "${PROJECT_NAME}")
set(CPACK_MONOLITHIC_INSTALL ON)

if(WIN32)
    set(CPACK_GENERATOR "ZIP")
else()
    set(CPACK_GENERATOR "TGZ")
endif()

include(CPack)
