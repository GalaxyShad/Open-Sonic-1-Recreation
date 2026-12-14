#pragma once

#include "sonic/Camera.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/components/position.hpp"
#include <exception>
#include <stdexcept>
#include <vector>

class EntityPool {
public:
    EntityPool(Camera &camera) : m_camera(camera) { positions.reserve(MAX_POSITIONS); }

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
        if (positions.size() >= positions.capacity()) {
            throw std::runtime_error("too many positions");
        }
        positions.push_back(pos);
        return positions.back();
    }

private:
    std::list<Entity *> m_pool;
    std::list<Entity *> m_entitiesToDestroy;

    static constexpr std::size_t MAX_POSITIONS = 2048;
    std::vector<Position> positions;

    Camera &m_camera;

private:
    bool isEntityInsideView(Entity &entity);
    void legacyUpdate(Entity &entity);
    void legacyCleanup();
    void cleanup();
};