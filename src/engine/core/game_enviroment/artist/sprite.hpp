#pragma once

#include "engine/core/game_enviroment/artist/texture.hpp"
#include "engine/core/game_enviroment/artist/rect.hpp"
#include "engine/core/game_enviroment/artist/vector2d.hpp"

namespace art {

struct Sprite {
    const Texture &texture;
    Rect rect;
    Vector2D<float> offset;

    Sprite& operator=(const Sprite& other) {
        if (this != &other) {
            // Note: texture cannot be reassigned, so we skip it
            rect = other.rect;
            offset = other.offset;
        }
        return *this;
    }

    static Sprite withCenterOffset(const Texture& tex, Rect rect) {
        Sprite spr = {
            .texture = tex,
            .rect = rect
        };

        spr.setOffsetCenter();

        return spr;
    }

    void setOffsetCenter() {
        offset = {
            .x = rect.width / 2,
            .y = rect.height / 2,
        };
    }
};

} // namespace art
