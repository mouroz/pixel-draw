#pragma once

#include <vector>
#include <cstdint>
#include <GL/gl.h>

#include "screen_buffer.hpp"



// Creates an empty OpenGL texture
GLuint create_empty_texture(int w, int h);

// Updates texture with buffer data
void update_opengl_texture(GLuint texture, const pixelBufferRGBA& buffer);