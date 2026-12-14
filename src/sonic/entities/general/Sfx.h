#pragma once
#include "sonic/entities/Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "sonic/entities/components/visuals.hpp"
#include "engine/entity/entity-pool.hpp"

class SingleAnimationEffect : public Entity {
public:
    SingleAnimationEffect(
        Position& pos,
        Visuals& vis, 
        art::Artist &artist,
        art::Animation &anim,
        EntityPool& pool
    ) 
        : Entity(pos)
        , animator_(anim)
        , m_pool(pool)
        , artist_(artist)
        , vis_(vis)
    {}

    void init(){
        animator_.setSpeed(0.01f);
    }

    void d_update() override {
        animator_.tick();
        liveTimer++;
        if (liveTimer >= 8) {
            m_pool.destroy(*this);
        }
        
        vis_.sprite = animator_.getCurrentFrame();
    }


private:
    art::Artist &artist_;
    int liveTimer = 0;
    art::Animator animator_;
    EntityPool& m_pool;
    Visuals& vis_;
};
