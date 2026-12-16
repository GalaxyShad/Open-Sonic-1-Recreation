#pragma once

#include "sonic/entities/Entity.h"
#include "engine/entity/entity-pool.hpp"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "sonic/entities/components/visuals.hpp"

#include <iostream>
using namespace std;

class Spikes : public Entity
{
    public:
        // enum Dir {DIR_RIGHT, DIR_UP, DIR_LEFT, DIR_DOWN}; 
        Spikes(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Animation &anim
        )
            : Entity(_pos)
            , animator_(anim)
            , anim_(anim)
            , artist_(artist)
            , vis_(vis)
        {}
        Spikes(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Animation &anim,
            uint8_t type,
            EntityPool& pool
        )
            : Entity(_pos)
            , animator_(anim)
            , anim_(anim)
            , artist_(artist)
            , vis_(vis)
        {
            int spacing = 16;
            int count = 3;
            switch(type & 0xF0) {
                case 0x20: count = 1; break; // 1 hor
                case 0x30: spacing = 24; break; // 3 wide hor
                case 0x40: spacing = 24; count = 6; break; // 6 wide hor
                case 0x50: count = 1; break; // 1 ver
            }
            for(int i = 1; i < count / 3+1; i++) {
                auto [pos1, vis1] = pool.getWorld().archPosVis_.next(v2f(_pos.x + spacing * i, _pos.y), {.sprite = anim_.frames[0]});
                pool.legacy_rawPool().push_back(new Spikes(pos1, vis1, artist_, anim_));
                auto [pos2, vis2] = pool.getWorld().archPosVis_.next(v2f(_pos.x - spacing * i, _pos.y), {.sprite = anim_.frames[0]});
                pool.legacy_rawPool().push_back(new Spikes(pos2, vis2, artist_, anim_));
            }

            // living = false;
        }


        uint8_t d_getType() override { return TYPE_SPIKES; }

        void init() { 
            dv_hitBoxSize = v2f(8, 32); 
            animator_.setSpeed(0.f);
        }
        void d_update(){
            vis_.sprite = animator_.getCurrentFrame();
        }

        bool d_isSolid() override { return true; }

        bool d_isPlatform() override { return true; }
        //void loop() { return; }
    private:
        art::Artist &artist_;
        art::Animator animator_;
        art::Animation &anim_;
        Visuals& vis_;
};