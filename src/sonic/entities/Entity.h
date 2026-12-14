#pragma once

#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/color.hpp"
#include "sonic/entities/components/position.hpp"
#include <list>
#include <optional>
#include <vector>

#define TEX_OBJECTS 0
#define TEX_GHZ_GIMM 1
#define TEX_GHZ_TILES 2

#include "sonic/Camera.h"

enum Types {
    TYPE_UNKNOWN,
    TYPE_PLAYER,
    TYPE_RING,
    TYPE_SPRING,
    TYPE_MONITOR,
    TYPE_SIGN_POST,
    TYPE_LAYER_SWITCH,
    TYPE_ENEMY,
    TYPE_EN_MOTOBUG,
    TYPE_BRIDGE,
    TYPE_BRIDGE_CNTRL,
    TYPE_GHZ_SLP_PLATFORM,
    TYPE_PLATFORM,
    TYPE_BULLET,
    TYPE_SPIKES,
    TYPE_STUBE_CNTRL,
    TYPE_PARTICLE
};

class EntityHitBox {
public:
    EntityHitBox(Position &position, v2i radius)
        : m_radius(radius), m_position(position) {}

    v2f position() const { return {m_position.x, m_position.y}; }
    v2i radius() const { return m_radius; }

    float left() const { return m_position.x - (float)m_radius.x; }
    float top() const { return m_position.y - (float)m_radius.y; }
    float right() const { return m_position.x + (float)m_radius.x; }
    float bottom() const { return m_position.y + (float)m_radius.y; }

    bool isOverlappingWith(const EntityHitBox &other) const {
        return (left() < other.right() && right() > other.left() &&
                top() < other.bottom() && bottom() > other.top());
    }

private:
    Position &m_position;
    v2i m_radius;
};



#define DO_NOTHING_BY_DEFAULT
class Entity {
public:
    Entity() = delete;

    Entity(Position& _pos) : dv_pos(_pos), dv_startPos(_pos) {};

    // Basic methods
    virtual void init() { DO_NOTHING_BY_DEFAULT }
    virtual void d_update() { }
    virtual void draw(Camera &cam) { DO_NOTHING_BY_DEFAULT }

    virtual std::optional<EntityHitBox> chitbox() {
        return std::nullopt;
    }

    // Events
    virtual void onDestroy() { DO_NOTHING_BY_DEFAULT }
    virtual void onOutOfView() { DO_NOTHING_BY_DEFAULT }
    virtual void onHitboxCollision(Entity &entity) { DO_NOTHING_BY_DEFAULT }

    template <typename T> T &castTo() { return *((T *)this); }

    // Deprecated
    virtual void d_reactingToOthers(std::list<Entity *> &entities) { return; }
    void d_setPos(Position pos) { this->dv_pos = pos; }
    v2f d_getPos() { return {dv_pos.x, dv_pos.y}; }
    void d_goToStartPos() { dv_pos = dv_startPos; }
    v2f d_getStartPos() { return {dv_startPos.x, dv_startPos.y }; }
    void d_setHitBoxSize(v2f _size) { dv_hitBoxSize = _size; };
    v2f d_getHitBoxSize() { return dv_hitBoxSize; };
    bool d_entMeeting(Entity &ent, v2i meetSize);
    virtual void d_destroy() { dv_living = false; }
    virtual uint8_t d_getType() { return TYPE_UNKNOWN; }
    bool d_isSolid() { return dv_solid; }
    bool d_isPlatform() { return dv_platform; }
    bool d_isPlatPushUp() { return dv_platPushUp; }
    bool d_isLiving() { return dv_living; };
    bool d_isInCamera(Camera &cam);
    bool d_collisionRight(Entity &ent, uint32_t shiftY = 0);
    bool d_collisionLeft(Entity &ent, uint32_t shiftY = 0);
    bool d_collisionTop(Entity &ent, uint32_t shiftY = 0);
    bool d_collisionBottom(Entity &ent, uint32_t shiftY = 0);
    bool d_collisionBottomPlatform(Entity &ent, uint32_t shiftY = 0);
    bool d_collisionMain(Entity &ent, uint32_t shiftY = 0);

protected:
    // Deprecated variables
    bool dv_solid = false;
    bool dv_platform = false;
    bool dv_platPushUp = true;
    bool dv_living = true;

    Position& dv_pos;
    Position dv_startPos;
    v2f dv_hitBoxSize = v2f(16, 16);
};
#undef NOTHING


static void drawHitBox(EntityHitBox& hitbox, Camera &cam, art::Artist &artist) {
    artist.drawRectangleRadius(
            {.x = static_cast<float>(hitbox.radius().x),
             .y = static_cast<float>(hitbox.radius().y)},
            {.x = hitbox.position().x - cam.getPos().x,
             .y = hitbox.position().y - cam.getPos().y},
            {.borderColor = art::Color::fromARGB(0xAAFF00FF),
             .borderThickness = 1.f,
             .fillColor = art::Color::fromARGB(0)});
}