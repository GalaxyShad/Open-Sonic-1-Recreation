#ifndef SONIC_ENTITIES_COMPONENTS_POSITION_HPP_
#define SONIC_ENTITIES_COMPONENTS_POSITION_HPP_

#include "engine/core/Geometry.h"
struct Position {
    float x;
    float y;

    Position() = default;

    Position(v2f p) {
        x = p.x;
        y = p.y;
    }
};

#endif // SONIC_ENTITIES_COMPONENTS_POSITION_HPP_