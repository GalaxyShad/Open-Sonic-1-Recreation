#pragma once

#include "sonic/entities/general/Enemy.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "sonic/terrain/new-terrain.hpp"
#include "sonic/terrain/terrain-sensor.hpp"

#include <list>

#define MOTOBUG_SPD 1
#define BUZZ_SPD 4
#define CRAB_SPD 0.5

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

class EnChopper : public Enemy {
public:
    EnChopper(v2f _pos, artist_api::Artist &artist, artist_api::Animation &anim, artist_api::Animation &animExplosion)
        : Enemy(_pos), artist_(artist), animExplosion_(animExplosion), animator_(anim) {}
    void init();
    void d_update();
    void draw(Camera &cam) override {
        auto &spr = animator_.getCurrentFrame();
        artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                               .y = dv_pos.y - cam.getPos().y});
    }
    void d_draw(Camera &cam) override {}

    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

private:
    artist_api::Artist &artist_;
    artist_api::Animation &animExplosion_;
    artist_api::Animator animator_;
    float ysp = 0;
};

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
    void d_draw(Camera &cam) override {}
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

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

struct EnBuzzAnimations {
    artist_api::Animation &animBody;
    artist_api::Animation &animWings;
    artist_api::Animation &animTurbo;
    artist_api::Animation &animFire;
};

class EnBuzz : public Enemy {
public:
    EnBuzz(v2f _pos, artist_api::Artist &artist, EnBuzzAnimations &anims, artist_api::Animation &animExplosion, artist_api::Animation &animBullet)
        : Enemy(_pos), artist_(artist), animator_(anims.animBody), animatorWings_(anims.animWings), animatorTurbo_(anims.animTurbo), animatorFire_(anims.animFire), animationBullet_(animBullet) {}
    void init();
    void d_update();
    void draw(Camera &cam) override {
        // auto &spr = animator_.getCurrentFrame();
        // cam.getScr().artist().drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
        //                                        .y = dv_pos.y - cam.getPos().y});
    }
    void d_draw(Camera &cam);
    void d_reactingToOthers(std::list<Entity *> &entities);
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

private:
    artist_api::Artist &artist_;
    artist_api::Animator animator_;
    artist_api::Animator animatorWings_;
    artist_api::Animator animatorTurbo_;
    artist_api::Animator animatorFire_;
    artist_api::Animation &animationBullet_;

    float xsp = BUZZ_SPD;
    int moveTimer = 0;
    int idleTimer = 8;
    int fireTimer = 0;
    bool faceRight = false;
    bool fired = false;
};

class Bullet : public Entity {
public:
    Bullet(v2f _pos, artist_api::Artist &artist, artist_api::Animation &anim, uint8_t _mode, int _dir = -1) : Entity(_pos), artist_(artist), animator_(anim) {
        mode = _mode;
        dir = _dir;
        init();
    }
    void init();
    void d_update();
    void d_draw(Camera &cam);
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

private:
    artist_api::Artist &artist_;
    artist_api::Animator animator_;
    
    float ysp = 0;
    float xsp = 0;
    uint8_t mode = 0; // 0 - Buzz 1 - Crab
    int dir = -1;
    const float grv = 0.21875;
};
