#pragma once

#include "engine/core/game_enviroment/IStorableResource.h"

namespace art {

struct Texture : public IStorableResource {
    ~Texture() override = default;
};

} // namespace art
