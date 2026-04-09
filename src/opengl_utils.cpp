#include <vector>
#include <cstdint>
#include <GL/gl.h>

#include "opengl_utils.hpp"
#include "screen_buffer.hpp"





GLuint create_empty_texture(int w, int h) {
    GLuint texture;
    glGenTextures(1, &texture); // generate texture ID
    glBindTexture(GL_TEXTURE_2D, texture); // activate texture to modify

    // set texture parameters: gl_neares: pixelated, gl_clamp_to_edge: no tiling
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // row alignment = 1 byte (no padding)

    // allocate empty texture
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        w,
        h,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        nullptr
    );
    return texture;
}

void update_opengl_texture(GLuint texture, const pixelBufferRGBA& buffer) {
    glBindTexture(GL_TEXTURE_2D, texture); //activate texture to modify
    glTexSubImage2D( //upload buffer data to texture
        GL_TEXTURE_2D,
        0,
        0, 0,
        buffer.width, 
        buffer.height,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        buffer.data()
    );
}