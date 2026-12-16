#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "sonic/entities/components/visuals.hpp"

class GimGHZ_Stone : public Entity
{
    public: GimGHZ_Stone(
        Position& _pos,
        Visuals& vis, 
        art::Artist &artist,
        art::Sprite &spr
    )
        : Entity(_pos)
        , spr_(spr)
        , artist_(artist)
        , vis_(vis)
    {}
        void init();
        void d_update() {
            vis_.sprite = spr_;
        }
        uint8_t d_getType() override { return TYPE_UNKNOWN; }

        bool d_isSolid() override { return true; }

        bool d_isPlatform() override { return true; }
    private:
        art::Artist &artist_;
        art::Sprite spr_;
        Visuals& vis_;
};
