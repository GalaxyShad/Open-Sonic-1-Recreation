#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"

class GimGHZ_Stone : public Entity
{
    public: GimGHZ_Stone(Position& _pos, art::Artist &artist, art::Sprite &spr) : Entity(_pos), spr_(spr), artist_(artist) {}
        void init();
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y});
        }
        uint8_t d_getType() override { return TYPE_UNKNOWN; }

        bool d_isSolid() override { return true; }

        bool d_isPlatform() override { return true; }
    private:
        art::Artist &artist_;
        art::Sprite spr_;
};
