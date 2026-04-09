#pragma once
#include <cstdint>
#include "screen_buffer.hpp"

struct RGBA {
    uint8_t r=255;
    uint8_t g=255;
    uint8_t b=255;
    uint8_t a=255;
};

namespace colors {
    constexpr const RGBA WHITE = {255, 255, 255, 255};
    constexpr const RGBA BLACK = {0, 0, 0, 255};
    constexpr const RGBA RED = {255, 0, 0, 255};
    constexpr const RGBA GREEN = {0, 255, 0, 255};
    constexpr const RGBA BLUE = {0, 0, 255, 255};
    constexpr const RGBA TRANSPARENT = {0, 0, 0, 0};
}
