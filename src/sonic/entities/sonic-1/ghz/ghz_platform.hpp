#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "sonic/entities/components/visuals.hpp"
#include "engine/core/game_enviroment/artist/sprite.hpp"

class GimGHZ_Platform : public Entity 
{
    public: 
        GimGHZ_Platform(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Sprite &spr,
            int _dir = 0,
            bool _mooving = false,
            bool _canFall = false
        )
            : Entity(_pos)
            , spr_(spr)
            , artist_(artist)
            , vis_(vis)
        { dir = _dir; mooving = _mooving; canFall = _canFall; }
        void init();
        void d_update();
        int getDir() {return dir;}
        float getSpd() { return xsp; }

        void onOutOfView() override {
            init();            
        }


        bool isCanFall()  { return canFall; }
        bool isFalling()  { return falling; }
        void setFalling(bool flag) { if (falling != flag) {falling = flag; fallTimer = 10;} }


        enum {DIR_RIGHT, DIR_LEFT, DIR_UP, DIR_DOWN};

        uint8_t d_getType() override { return TYPE_PLATFORM; }

        bool d_isPlatform() override { return dv_platform; }
    private:
        art::Artist &artist_;
        art::Sprite spr_;
        Visuals& vis_;
        int dir = 0; // 0 - right 1 - left 2 - up 3 - down
        float angle;
        float xsp = 0;
        float ysp = 0;
        bool mooving = false;

        bool canFall = false;
        bool falling = false;
        int fallTimer = -1;

        const float spd = 1;

        bool dv_platform = false;
};
