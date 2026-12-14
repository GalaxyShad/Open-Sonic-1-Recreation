#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_

#include "engine/core/game_enviroment/artist/Artist.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/general/Enemy.h"
#include "sonic/entities/components/visuals.hpp"

class EnChopper : public Enemy {
public:
    EnChopper(
        Position& _pos,
        Visuals& vis, 
        art::Artist &artist,
        art::Animation &anim,
        art::Animation &animExplosion
    )
        : Enemy(_pos)
        , artist_(artist)
        , animExplosion_(animExplosion)
        , animator_(anim)
        , vis_(vis)
    {}
    void init();
    void d_update();

    uint8_t d_getType() override { return TYPE_ENEMY; }
private:
    art::Artist &artist_;
    art::Animation &animExplosion_;
    art::Animator animator_;
    Visuals& vis_;
    float ysp = 0;
};


#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_