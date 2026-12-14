#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_

#include "sonic/entities/general/Enemy.h"
#include "engine/entity/entity-pool.hpp"
#include "sonic/terrain/terrain-sensor.hpp"

#define CRAB_SPD 0.5

class EnCrab : public Enemy {
public:
    EnCrab(Position& pos, art::Artist &artist, art::Animation &anim, art::Animation &animExplosion, art::Animation &animBullet, EntityPool &pool, terrain::Terrain &terrain)
        : Enemy(pos), m_pool(pool), artist_(artist), animExplosion_(animExplosion), animator_(anim), m_sensor({pos.x, pos.y}, terrain::SensorDirection::DOWN, terrain, artist), animationBullet_(animBullet) {
    }
    void init();
    void d_update();
    void draw(Camera &cam) override {
        auto &spr = animator_.getCurrentFrame();
        artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                               .y = dv_pos.y - cam.getPos().y});
    }
    uint8_t d_getType() override { return TYPE_ENEMY; }

private:
    art::Artist &artist_;
    art::Animation &animExplosion_;
    art::Animator animator_;
    art::Animation &animationBullet_;

    void trnCollision();
    float xsp = CRAB_SPD;
    int moveTimer = 0;
    bool faceRight = true;
    bool bulFlag = false;
    EntityPool &m_pool;

    int m_tick = 0;
    terrain::Sensor m_sensor;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_