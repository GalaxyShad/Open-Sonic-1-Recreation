#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "ghz_bridge.hpp"

class GimGHZ_BridgeController : public Entity
{
    public: GimGHZ_BridgeController(v2f _pos, art::Artist &artist, art::Sprite &spr, uint8_t count, std::list<Entity*>& ent);
        void init();
        void d_update();
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
        uint8_t d_getType() override { return TYPE_UNKNOWN; }
    private:
        art::Artist &artist_;
        art::Sprite &spr_;
        GimGHZ_Bridge** segments;
        int segmentsCount;
        int curSegment = 0;
        int angle = 0;
};
