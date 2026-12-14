#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "sonic/entities/components/visuals.hpp"

class GimGHZ_Bridge : public Entity
{   
    public: GimGHZ_Bridge();
        GimGHZ_Bridge(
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
        bool isActive() { return active; }
        void setActive(bool _active) { active = _active;}
        void init();
        void d_update(){
            vis_.sprite = spr_;
        }
        float getY();

        int maxDepression = 0;
        int number = 0;
        int count = 0;

        uint8_t d_getType() override { return TYPE_BRIDGE; }

        bool d_isPlatform() override { return true; }
    private:
        art::Artist &artist_;
        art::Sprite spr_;
        bool active = false;
        Visuals& vis_;
};
