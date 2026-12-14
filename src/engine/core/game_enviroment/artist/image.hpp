#pragma once

#include "engine/core/game_enviroment/artist/image_bitmap.hpp"
#include "engine/core/game_enviroment/artist/color.hpp"
#include "engine/core/game_enviroment/artist/vector2d.hpp"

namespace art {

class Image final {
public:
    enum class PixelFormat {
        ARGB,
    };
public:
    Image(Vector2D<size_t> size) { 
        bitmap_.size_.x = size.x,
        bitmap_.size_.y = size.y,
        bitmap_.buffer_.resize(size.x * size.y * 4); 
    }

    void setPixel(int x, int y, Color color) {
        auto pos = (y * bitmap_.size_.x + x) * 4;

        bitmap_.buffer_[pos + 3] = color.alpha;
        bitmap_.buffer_[pos + 0] = color.red;
        bitmap_.buffer_[pos + 1] = color.green;
        bitmap_.buffer_[pos + 2] = color.blue;
    }

    Color getPixel(int x, int y) {
        auto pos = (y * bitmap_.size_.x + x) * 4;

        Color px = {.alpha = bitmap_.buffer_[pos + 3],
                    .red = bitmap_.buffer_[pos + 0],
                    .green = bitmap_.buffer_[pos + 1],
                    .blue = bitmap_.buffer_[pos + 2]};

        return px;
    }

    const ImageBitmap& bitmap() { return bitmap_; }

private:
    ImageBitmap bitmap_;
};

} // namespace art
