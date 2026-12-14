#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

class GimGHZ_Platform : public Entity 
{
    public: 
        GimGHZ_Platform(v2f _pos, artist_api::Artist &artist, artist_api::Sprite &spr, int _dir = 0, bool _mooving = false, bool _canFall = false) : Entity(_pos), spr_(spr), artist_(artist)
            { dir = _dir; mooving = _mooving; canFall = _canFall; }
        void init();
        void d_update();
        void draw(Camera &cam) override {
            artist_.drawSprite(spr_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y});
        }
        int getDir() {return dir;}
        float getSpd() { return xsp; }

        void onOutOfView() override {
            init();            
        }


        bool isCanFall()  { return canFall; }
        bool isFalling()  { return falling; }
        void setFalling(bool flag) { if (falling != flag) {falling = flag; fallTimer = 10;} }

        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

        enum {DIR_RIGHT, DIR_LEFT, DIR_UP, DIR_DOWN};

        uint8_t d_getType() override { return TYPE_PLATFORM; }
    private:
        artist_api::Artist &artist_;
        artist_api::Sprite spr_;
        int dir = 0; // 0 - right 1 - left 2 - up 3 - down
        float angle;
        float xsp = 0;
        float ysp = 0;
        bool mooving = false;

        bool canFall = false;
        bool falling = false;
        int fallTimer = -1;

        const float spd = 1;
};
