#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGhz_BridgeColumn : public Entity {
    public:
        GimGhz_BridgeColumn(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr, bool flip) : 
            Entity(_pos), spr_(spr), flip(flip), artist_(artist) { }
        void init() {}
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y}, {.flipHorizontal=flip});
        }
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
        bool flip = false;
};
