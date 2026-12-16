#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"

class GimGHZ_Wall : public Entity
{
    public: 
        GimGHZ_Wall(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Sprite &spr,
            bool _ghost=false
        )
            : Entity(_pos)
            , spr_(spr)
            , artist_(artist)
            , vis_(vis)
        { dv_solid = !_ghost; }
        void init() {
            dv_hitBoxSize = v2f(16, 64);  
            // solid = true;

        };
        void d_update() {
            vis_.sprite = spr_;
        }

        bool d_isSolid() override { return dv_solid; }

    private:
        art::Artist &artist_;
        art::Sprite spr_;
        Visuals& vis_;
        bool dv_solid;
};
