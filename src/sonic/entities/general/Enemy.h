#pragma once

#include "sonic/entities/Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "sonic/entities/components/visuals.hpp"
#include "sonic/entities/components/position.hpp"

class Enemy : public Entity
{
    public:
        Enemy(Position& _pos) : Entity(_pos){}
        void setAbilityToDying(bool _canDie) { canDie = _canDie; };
        void onOutOfView() override {
            dv_pos = dv_startPos;
        }
    private:
        bool canDie = true;
};

class EnemyScore : public Entity {
    public:
        enum Points { P_100, P_200, P_500, P_1000 };
        EnemyScore(
            Position& _pos,
            Visuals& vis, 
            art::Artist &artist,
            art::Animation &anim,
            Points points
        )
            : Entity(_pos)
            , artist_(artist)
            , animator_(anim)
            , points(points)
            , vis_(vis)
        { init(); }

        void init() {
            dv_pos.y -= 3;
            tick = 0;
            // dv_anim.create(TEX_OBJECTS);
            // dv_anim.set(70+points, 70+points, 0);
            animator_.setSpeed(0.0f);
        }

        void d_update() {
            if (tick < 30)  
                dv_pos.y -= 2;
            if (tick > 40)
                dv_living = false;

            tick++;
            vis_.sprite = animator_.getCurrentFrame();
        }


    private:
        art::Artist &artist_;
        art::Animator animator_;
        Visuals& vis_;
        Points points;
        int tick;
};