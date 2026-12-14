#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGHZ_Stone : public Entity
{
    public: GimGHZ_Stone(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr) : Entity(_pos), spr_(spr), artist_(artist) {}
        void init();
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y});
        }
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
        uint8_t d_getType() override { return TYPE_UNKNOWN; }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
};
