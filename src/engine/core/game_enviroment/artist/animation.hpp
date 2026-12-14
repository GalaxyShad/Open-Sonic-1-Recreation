#pragma once

#include <vector>
#include "engine/core/game_enviroment/artist/sprite.hpp"

namespace art {

struct Animation {
    std::vector<Sprite> frames;
};

} // namespace art
