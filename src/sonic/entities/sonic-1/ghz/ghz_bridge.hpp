#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGHZ_Bridge : public Entity
{   
    public: GimGHZ_Bridge();
        GimGHZ_Bridge(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr) : Entity(_pos), spr_(spr), artist_(artist) {}
        bool isActive() { return active; }
        void setActive(bool _active) { active = _active;}
        void init();
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y});
        }
        float getY();

        int maxDepression = 0;
        int number = 0;
        int count = 0;

        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
        uint8_t d_getType() override { return TYPE_BRIDGE; }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
        bool active = false;
};
