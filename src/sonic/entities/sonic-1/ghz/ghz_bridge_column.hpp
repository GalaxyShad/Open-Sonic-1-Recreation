#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"

class GimGhz_BridgeColumn : public Entity {
    public:
        GimGhz_BridgeColumn(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Sprite &spr,
            bool flip
        )
            : Entity(_pos)
            , spr_(spr)
            , flip(flip)
            , artist_(artist)
            , vis_(vis)
        {}
        void init() {}
        void d_update(){
            vis_.sprite = spr_;
            vis_.flip.x = flip;
        }
    private:
        art::Artist &artist_;
        art::Sprite spr_;
        bool flip = false;
        Visuals& vis_;
};
