#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_

#include "sonic/entities/general/Enemy.h"
#include "sonic/terrain/terrain-sensor.hpp"
#include "sonic/entities/components/visuals.hpp"

class EnMotobug : public Enemy {
public:
    EnMotobug(
        Position& pos,
        Visuals& vis, 
        art::Artist &artist,
        art::Animation &anim,
        art::Animation &animExplosion,
        terrain::Terrain &terrain
    )
        : Enemy(pos)
        , artist_(artist)
        , animExplosion_(animExplosion)
        , animator_(anim)
        , m_sensor({pos.x, pos.y}, terrain::SensorDirection::DOWN, terrain, artist)
        , vis_(vis)
    {}
    void init();
    void d_update();
    void draw(Camera &cam) override;
    uint8_t d_getType() override { return TYPE_ENEMY; }
private:
    art::Artist &artist_;
    art::Animation &animExplosion_;
    art::Animator animator_;
    terrain::Sensor m_sensor;
    Visuals& vis_;

    void trnCollision();
    int dir = -1;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_