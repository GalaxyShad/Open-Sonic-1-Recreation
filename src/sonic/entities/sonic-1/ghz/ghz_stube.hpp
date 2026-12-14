#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"


class GimGHZ_STube : public Entity
{
   public:
        GimGHZ_STube(Position& _pos, uint8_t _mode) : Entity(_pos) { mode = _mode;}
        void init() {
            dv_hitBoxSize = v2f(16, 64);
        }
        void d_update() {}
        void draw(Camera &cam) override {
        }
        uint8_t getMode() {return mode; };

        uint8_t d_getType() override { return TYPE_STUBE_CNTRL; }
    private:
        uint8_t mode;
};
