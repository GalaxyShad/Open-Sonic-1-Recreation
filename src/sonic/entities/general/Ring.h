#pragma once
#include "sonic/entities/Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "sonic/entities/Entity.h"
#include "sonic/entities/Player.h"
#include "Sfx.h"
#include "engine/entity/entity-pool.hpp"
#include "engine/game-loop-ticker.h"
#include "sonic/entities/components/position.hpp"
#include "sonic/entities/components/visuals.hpp"
#include "sonic/terrain/new-terrain.hpp"
#include "sonic/terrain/terrain-sensor.hpp"


struct RingAnimations {
    art::Animation &animIdle;
    art::Animation &animStars;
};

class Ring : public Entity {
public:
    Ring(
        Position& pos,
        Visuals& vis, 
        art::Artist &artist, 
        RingAnimations &anims, 
        EntityPool& entities, 
        terrain::Terrain &trn, 
        float xsp = 0, 
        float ysp = 0
    )
        : Entity(pos)
        , m_gndSensor({pos.x, pos.y}, terrain::SensorDirection::DOWN, trn, artist)
        , m_entities(entities)
        , m_spd(xsp, ysp)
        , animator_(anims.animIdle)
        , anims_(anims)
        , artist_(artist)
        , vis_(vis)
    {
        m_bouncing  = (xsp != 0 || ysp != 0);
        m_liveTimer = 256;
    }

    static Ring *CreateRow(EntityPool& entityPool, terrain::Terrain &_trn,
                           v2f startPosition, art::Artist &artist, RingAnimations &anims, int count
                           , float direction = 0.f, float spaceBetween = 0.f);

    std::optional<EntityHitBox> chitbox() override {
        return m_hitbox;
    }

    void init()   override;
    void d_update() override;

    uint8_t d_getType() override { return TYPE_RING; }

    bool isBounce() { return m_bouncing; }

    void onDestroy() override {
        auto [pos, vis] = m_entities.getWorld().archPosVis_.next({dv_pos}, {.sprite = anims_.animStars.frames[0]});
        m_entities.create(new SingleAnimationEffect(pos, vis, artist_, anims_.animStars, m_entities));
    }

    void onOutOfView() override {
        if (isBounce()) { /* TODO destroy */
        }
    }

    void onHitboxCollision(Entity &entity) override;

private:
    art::Artist &artist_;
    art::Animator animator_;
    RingAnimations anims_;
    bool            m_bouncing = false;
    v2f             m_spd = v2f(0, 0);
    EntityHitBox    m_hitbox = EntityHitBox(dv_pos, v2i(6, 6));
    terrain::Sensor m_gndSensor;
    int             m_liveTimer = 0;
    EntityPool&     m_entities;
    Visuals& vis_;
};