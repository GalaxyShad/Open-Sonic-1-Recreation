#pragma once
#include "sonic/entities/Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/Player.h"
#include "Sfx.h"
#include "engine/entity/entity-pool.hpp"
#include "engine/game-loop-ticker.h"
#include "sonic/terrain/new-terrain.hpp"
#include "sonic/terrain/terrain-sensor.hpp"


struct RingAnimations {
    artist_api::Animation &animIdle;
    artist_api::Animation &animStars;
};

class Ring : public Entity {
public:
    Ring(v2f pos, artist_api::Artist &artist, RingAnimations &anims, EntityPool& entities, terrain::Terrain &trn, float xsp = 0, float ysp = 0)
        : m_gndSensor(m_pos, terrain::SensorDirection::DOWN, trn, artist)
        , m_entities(entities)
        , m_spd(xsp, ysp)
        , m_pos(pos)
        , animator_(anims.animIdle)
        , anims_(anims)
        , artist_(artist)
    {
        m_bouncing  = (xsp != 0 || ysp != 0);
        m_liveTimer = 256;
    }

    static Ring *CreateRow(EntityPool& entityPool, terrain::Terrain &_trn,
                           v2f startPosition, artist_api::Artist &artist, RingAnimations &anims, int count
                           , float direction = 0.f, float spaceBetween = 0.f);

    ENTITY_EXPOSE_HITBOX(m_hitbox)

    void init()   override;
    void d_update() override;
    void draw(Camera &cam) override;

    EntityTypeID type() override { return EntityTypeID::RING; }

    bool isBounce() { return m_bouncing; }

    void onDestroy() override {
        m_entities.create(new SingleAnimationEffect(m_pos, artist_, anims_.animStars, m_entities));
    }

    void onOutOfView() override {
        if (isBounce()) { /* TODO destroy */
        }
    }

    void onHitboxCollision(Entity &entity) override;

private:
    artist_api::Artist &artist_;
    artist_api::Animator animator_;
    RingAnimations anims_;
    bool            m_bouncing = false;
    v2f             m_pos;
    v2f             m_spd = v2f(0, 0);
    EntityHitBox    m_hitbox = EntityHitBox(m_pos, v2i(6, 6), artist_);
    terrain::Sensor m_gndSensor;
    int             m_liveTimer = 0;
    EntityPool&     m_entities;

};