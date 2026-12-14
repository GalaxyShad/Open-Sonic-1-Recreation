#pragma once

#include <cstddef>
#include <vector>
#include "engine/core/game_enviroment/artist/color.hpp"
#include "engine/core/game_enviroment/artist/vector2d.hpp"

namespace art {

struct ImageBitmap {
    enum class PixelFormat {
        ARGB,
    };

    std::vector<u8> buffer_;
    Vector2D<size_t> size_;
    PixelFormat pixelFormat_ = PixelFormat::ARGB;
};

} // namespace art
