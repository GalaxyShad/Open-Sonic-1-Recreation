#ifndef SONIC_ENTITIES_COMPONENTS_VISUALS_HPP_
#define SONIC_ENTITIES_COMPONENTS_VISUALS_HPP_

#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "engine/core/game_enviroment/artist/vector2d.hpp"

struct Rotation {
    float angle;

    static Rotation fromDegrees(float deg) {
        return Rotation { .angle = deg };
    }
};

struct Visuals {
    art::Sprite& sprite;
    art::Vector2D<bool> flip;
    Rotation rotation;
};

#endif // SONIC_ENTITIES_COMPONENTS_VISUALS_HPP_