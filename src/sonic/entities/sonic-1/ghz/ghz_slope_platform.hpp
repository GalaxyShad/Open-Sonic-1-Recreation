#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "ghz_slope_platform_part.hpp"

class GimGHZ_SlpPlatform : public Entity {
    public: 
        GimGHZ_SlpPlatform(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr, std::list<Entity*>& ent, 
                           bool _left = false) : Entity(_pos), spr_(spr), ent(ent), artist_(artist) { isLeft = _left; }
        void init();
        void d_update();
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y}, {.flipHorizontal=isLeft});
        }
        void d_destroy() { if (deathTimer < 0) deathTimer = 32; } 
        
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

        uint8_t d_getType() override { return TYPE_GHZ_SLP_PLATFORM; }

        int getHeight(int x) 
        { 
            if (!isLeft) {
                if (x >= 0 && x < 96) 
                    return heights[x]; 
                else  if (x < 0)
                    return 13; 
                else 
                    return 29;
            } else {
                if (x >= 0 && x < 96) 
                    return heights[95 - x]; 
                else  if (x < 0)
                    return 29; 
                else 
                    return 13;    
            }
        }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite &spr_;
        int deathTimer;
        bool isLeft;
        int heights[96] = { 
            13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
            13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16,
            17, 17, 17, 17, 18, 18, 18, 18, 19, 19, 19, 19, 20, 20, 20, 20,
            21, 21, 21, 21, 22, 22, 22, 22, 23, 23, 23, 23, 24, 24, 24, 24,
            25, 25, 25, 25, 26, 26, 26, 26, 27, 27, 27, 27, 28, 28, 28, 28,
            29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29  
        };
        std::list<Entity*>& ent;
};
