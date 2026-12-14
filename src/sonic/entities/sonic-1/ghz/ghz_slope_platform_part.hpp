#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGHZ_SlpPlatformPart : public Entity {
    public: 
        GimGHZ_SlpPlatformPart(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr, int partIndex, bool _left = false) : 
            Entity(_pos), spr_(spr), partIndex(partIndex), left(_left), artist_(artist) 
            { timer = (35 - partIndex); }
        void d_update() { 
            if (timer > 0) timer--; 
            else ysp += 0.2;

            dv_pos.y += ysp;
        }
        void draw(Camera &cam) override {            
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y}, {.flipHorizontal=left});
        }

        uint8_t d_getType() override { return TYPE_PARTICLE; }
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
        int partIndex;
        int timer;
        float ysp = 0;
        bool left;

};
