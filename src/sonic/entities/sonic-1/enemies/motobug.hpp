#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_

#include "sonic/entities/general/Enemy.h"
#include "sonic/terrain/terrain-sensor.hpp"

class EnMotobug : public Enemy {
public:
    EnMotobug(v2f pos, artist_api::Artist &artist, artist_api::Animation &anim, artist_api::Animation &animExplosion, terrain::Terrain &terrain)
        : Enemy(pos), artist_(artist), animExplosion_(animExplosion), animator_(anim), m_sensor(pos, terrain::SensorDirection::DOWN, terrain, artist) {}
    void init();
    void d_update();
    void draw(Camera &cam) override {
        // auto &spr = animator_.getCurrentFrame();
        // cam.getScr().artist().drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
        //                                        .y = dv_pos.y - cam.getPos().y});
    }
    void d_draw(Camera &cam);
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

private:
    artist_api::Artist &artist_;
    artist_api::Animation &animExplosion_;
    artist_api::Animator animator_;
    terrain::Sensor m_sensor;

    void trnCollision();
    int dir = -1;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_MOTOBUG_HPP_