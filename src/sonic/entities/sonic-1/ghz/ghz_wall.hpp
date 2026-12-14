#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGHZ_Wall : public Entity
{
    public: 
        GimGHZ_Wall(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr, bool _ghost=false) : Entity(_pos), spr_(spr), artist_(artist) { dv_solid = !_ghost; }
        void init() {
            dv_hitBoxSize = v2f(16, 64);  
            // solid = true;

        };
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                    .y = dv_pos.y - cam.getPos().y});
        }
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
};
