
#pragma once

#include "sonic/Camera.h"
#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/image.hpp"
#include "engine/core/game_enviroment/artist/texture.hpp"
#include "engine/core/game_enviroment/artist/TextureLoader.h"
#include "new-terrain.hpp"

#include <SFML/Graphics.hpp>
#include <memory>

namespace terrain {

class TerrainDrawer {
public:
    TerrainDrawer(Camera &camera, Store<Chunk> &storeChunk, Layout &layout, uint8_t textureId,
                  Store<Tile> &storeTiles, std::unique_ptr<art::Texture> texTiles, art::Artist &artist, resource_store::TextureLoader &loader)
        : m_camera(camera), m_layout(layout), m_storeChunk(storeChunk),
          m_textureId(textureId), m_storeTiles(storeTiles), m_tex(std::move(texTiles)), artist_(artist), loader_(loader) {}

    virtual ~TerrainDrawer() = default;

    void allowDrawingCollisions(bool value) {
        initDebugCollisionView();

        m_debugCollisionView = value;
    }

    bool isDrawingCollisions() { return m_debugCollisionView; }

    void draw() const;
    void drawChunk(const Chunk &chunk, float x, float y) const;
    void drawChunkById(int chunkId, float x, float y) const;
    void drawChunkPart(const Chunk &chunk, v2f pos, irect rect) const;
    void drawChunkPartById(int chunkId, v2f pos, irect rect) const;

private:
    resource_store::TextureLoader &loader_;
    art::Artist &artist_;
    Camera &m_camera;
    Layout &m_layout;
    Store<Chunk> &m_storeChunk;
    Store<Tile> &m_storeTiles;

    bool m_debugCollisionView = false;

    std::unique_ptr<art::Texture> m_tex;
    std::unique_ptr<art::Image> m_imgTiles = nullptr;
    std::unique_ptr<art::Texture> m_texTiles = nullptr;

    uint8_t m_textureId;

private:
    void initDebugCollisionView();
    void drawChunkBlockDebug(terrain::ChunkBlock &block, float x, int j,
                             float y, int i) const;
};

} // namespace terrain