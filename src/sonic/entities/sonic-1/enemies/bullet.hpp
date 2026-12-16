#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_

#include "engine/core/game_enviroment/artist/Animator.h"
#include "sonic/entities/components/visuals.hpp"
#include "sonic/entities/Entity.h"

class Bullet : public Entity {
public:
    Bullet(
        Position& _pos,
        Visuals& vis, 
        art::Artist &artist,
        art::Animation &anim,
        uint8_t _mode,
        int _dir = -1
    )
        : Entity(_pos)
        , artist_(artist)
        , animator_(anim)
        , vis_(vis)
    {
        mode = _mode;
        dir = _dir;
        init();
    }
    void init();
    void d_update();
    uint8_t d_getType() override { return TYPE_BULLET; }

private:
    art::Artist &artist_;
    art::Animator animator_;
    Visuals& vis_;
    
    float ysp = 0;
    float xsp = 0;
    uint8_t mode = 0; // 0 - Buzz 1 - Crab
    int dir = -1;
    const float grv = 0.21875;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_