#pragma once

#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "sonic/Camera.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/components/position.hpp"
#include "sonic/entities/components/visuals.hpp"
#include <exception>
#include <stdexcept>
#include <utility>
#include <vector>

struct ArchPosVisuals {
    std::vector<Position> pos;
    std::vector<Visuals> vis;

    std::pair<Position&, Visuals&> next(Position p, Visuals v) {
        if (pos.size() >= pos.capacity()) {
            throw std::runtime_error("too many positions");
        }

        pos.push_back(p);
        vis.push_back(v);

        return { pos.back(), vis.back() };
    }
};

struct World {
    explicit World() {
        const int reserved = 2048;

        archPosVis_.pos.reserve(reserved);
        archPosVis_.vis.reserve(reserved);
    }

    ArchPosVisuals archPosVis_;
};

class EntityPool {
public:
    EntityPool(Camera &camera, art::Sprite& emptySpr) 
        : m_camera(camera)
        , emptySpr_(emptySpr)    
    { }

    void init();
    void create(Entity *entity);
    void destroy(Entity &entity);
    void update();
    void draw();
    void clear() {
        for (auto &it : m_pool) {
            delete it;
        }
        m_pool.clear();
    }

    std::list<Entity *> &legacy_rawPool() { return m_pool; }

    Position& nextPos(Position pos) {
        auto [p, v] = w_.archPosVis_.next(pos, Visuals { .sprite = emptySpr_ });

        return p;
    }

    World& getWorld() { return w_; }

private:
    std::list<Entity *> m_pool;
    std::list<Entity *> m_entitiesToDestroy;

    World w_;
    art::Sprite& emptySpr_;

    Camera &m_camera;

private:
    bool isEntityInsideView(Entity &entity);
    void legacyUpdate(Entity &entity);
    void legacyCleanup();
    void cleanup();
};