#pragma once

#include "sonic/entities/Entity.h"
#include "engine/entity/entity-pool.hpp"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/animation.hpp"

#include <iostream>
using namespace std;

class Spikes : public Entity
{
    public:
        // enum Dir {DIR_RIGHT, DIR_UP, DIR_LEFT, DIR_DOWN}; 
        Spikes(Position& _pos, art::Artist &artist, art::Animation &anim) : Entity(_pos), animator_(anim), anim_(anim), artist_(artist) {}
        Spikes(Position& _pos, art::Artist &artist, art::Animation &anim, uint8_t type, EntityPool& pool) : Entity(_pos), animator_(anim), anim_(anim), artist_(artist)  {

            int spacing = 16;
            int count = 3;
            switch(type & 0xF0) {
                case 0x20: count = 1; break; // 1 hor
                case 0x30: spacing = 24; break; // 3 wide hor
                case 0x40: spacing = 24; count = 6; break; // 6 wide hor
                case 0x50: count = 1; break; // 1 ver
            }
            for(int i = 1; i < count / 3+1; i++) {
                pool.legacy_rawPool().push_back(new Spikes(pool.nextPos(v2f(_pos.x + spacing * i, _pos.y)), artist_, anim_));
                pool.legacy_rawPool().push_back(new Spikes(pool.nextPos(v2f(_pos.x - spacing * i, _pos.y)), artist_, anim_));
            }

            // living = false;
        }


        uint8_t d_getType() override { return TYPE_SPIKES; }

        void init() { 
            dv_hitBoxSize = v2f(8, 32); 
            animator_.setSpeed(0.f);
        }
        void draw(Camera &cam) {
            auto &spr = animator_.getCurrentFrame();
            artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                     .y = dv_pos.y - cam.getPos().y});
        }

        bool d_isSolid() override { return true; }

        bool d_isPlatform() override { return true; }
        //void loop() { return; }
    private:
        art::Artist &artist_;
        art::Animator animator_;
        art::Animation &anim_;
};