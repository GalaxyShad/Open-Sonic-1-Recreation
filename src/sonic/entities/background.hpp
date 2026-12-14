#pragma once

#include "sonic/entities/Entity.h"
#include "sonic/entities/components/position.hpp"
#include "sonic/terrain/terrain-drawer.hpp"

#include <vector>


struct BackgroundLayer {
    int start;
    int size;
    float scrollRatio;
    float spd;

    BackgroundLayer(int start, int size, float scrollRatio, float spd) : 
        start(start), size(size), scrollRatio(scrollRatio), spd(spd) { }
        
};

class Background : public Entity {
public:
    Background(Position& pos, terrain::TerrainDrawer& terrainDrawer) : Entity(pos), m_terrainDrawer(terrainDrawer) {}

    void create(uint8_t _from, uint8_t _len);
    void draw(Camera& cam) override;
    void addLayer(int start, int end, float scrollRatio, float spd = 0.0);

    uint8_t d_getType() override { return TYPE_UNKNOWN; }
    

private:
    terrain::TerrainDrawer& m_terrainDrawer;

    uint8_t chunkFrom;
    uint8_t chunkCur;
    uint8_t chunkLen;
    int tick = 0;
    std::vector<BackgroundLayer> layers;

    void drawLayer(int layer, Camera& cam);
};
