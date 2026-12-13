#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_

#include "sonic/entities/general/Enemy.h"
#include "sonic/terrain/terrain-sensor.hpp"

#define CRAB_SPD 0.5

class EnCrab : public Enemy {
public:
    EnCrab(v2f pos, artist_api::Artist &artist, artist_api::Animation &anim, artist_api::Animation &animExplosion, artist_api::Animation &animBullet, std::list<Entity *> &_entities, terrain::Terrain &terrain)
        : Enemy(pos), artist_(artist), animExplosion_(animExplosion), animator_(anim), m_sensor(pos, terrain::SensorDirection::DOWN, terrain, artist), animationBullet_(animBullet) {
        entities = &_entities;
    }
    void init();
    void d_update();
    void draw(Camera &cam) override {
        auto &spr = animator_.getCurrentFrame();
        artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                               .y = dv_pos.y - cam.getPos().y});
    }
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
    uint8_t d_getType() override { return TYPE_ENEMY; }

private:
    artist_api::Artist &artist_;
    artist_api::Animation &animExplosion_;
    artist_api::Animator animator_;
    artist_api::Animation &animationBullet_;

    void trnCollision();
    float xsp = CRAB_SPD;
    int moveTimer = 0;
    bool faceRight = true;
    bool bulFlag = false;
    std::list<Entity *> *entities;

    int m_tick = 0;
    terrain::Sensor m_sensor;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_CRABMEAT_HPP_