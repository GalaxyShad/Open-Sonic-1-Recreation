#pragma once

#include <list>
#include <memory>
#include <vector>

#include "engine/core/game_enviroment/artist/TextureLoader.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "engine/core/game_enviroment/artist/texture.hpp"
#include "sonic/SonicResources.h"
#include "sonic/entities/Entity.h"
#include "engine/entity/entity-creator.hpp"
#include "engine/entity/entity-placement.hpp"
#include "engine/entity/entity-pool.hpp"
#include "engine/game-loop-ticker.h"
#include "sonic/terrain/terrain-loader.hpp"

#include "sonic/entities/sonic-1/ghz/ghz_stone.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_controller.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_column.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform_part.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_wall.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_stube.hpp"
#include "sonic/entities/sonic-1/ghz/sign_post.hpp"
#include "sonic/entities/sonic-1/object-ids-s1.hpp"
#include "sonic/entities/general/Enemy.h"
#include "sonic/entities/general/LayerSwitcher.h"
#include "sonic/entities/general/Monitor.h"
#include "sonic/entities/general/Ring.h"
#include "sonic/entities/general/Sfx.h"
#include "sonic/entities/general/Spikes.h"
#include "sonic/entities/general/Spring.h"
#include "sonic/entities/Player.h"

#include "sonic/Camera.h"
#include "sonic/terrain/terrain-drawer.hpp"
#include "LevelInformer.h"

#include "sonic/player/player-sensor.hpp"

#define TILE_HEIGHTS_BUFF_SIZE 4096
#define TILE_ANGLES_BUFF_SIZE  256

enum class GameType {
    SONIC_1,
    SONIC_CD,
    SONIC_2,
    SONIC_3K,
};

struct LevelMeta {
    std::string zoneName;
    std::string shortZoneName;
    int actNumber;
};

class Level {
private:
    LevelMeta meta_;

public:
    Level(
        terrain::Terrain& terrain,
        std::vector<EntityPlacement>& entities,
        GameType gameType,
        IInputMgr& input, 
        dj::Dj& dj,
        v2f playerStartPosition,
        terrain::Store<terrain::Tile>& storeTile,
        std::unique_ptr<art::Texture> texBlocks,
        ResourceStore &store,
        art::Artist &artist,
        resource_store::TextureLoader &loader,
        LevelMeta meta = {}
    ) 
        : m_terrain(terrain)
        , m_entityPool(cam, store.get<art::Sprite>(store.map<SonicResources>().animations.sprites.greenHillZone.stone))
        , m_input(input)
        , m_dj(dj) 
        , m_gameType(gameType)
        , m_playerStartPosition(playerStartPosition)
        , m_terrainDrawer(cam, m_terrain.getChunkStore(), m_terrain.getLayout(), 255, storeTile, std::move(texBlocks), artist, loader)
        , store_(store)
        , artist_(artist)
        , meta_(meta)
    {
        EntityCreatorSonic1 ec(m_entityPool, m_terrain, store, artist);
        
        for (auto& plc : entities) {
            m_entityPool.create(ec.create(plc));
        }
    }
    void create();
    void free();

    bool isPlayerDied() { return playerDied; }
    bool isEnded() { return end; }

    void update();

    void draw();

    terrain::TerrainDrawer& getTerrainDrawer() { return m_terrainDrawer; } 

private:
    art::Artist &artist_;
    ResourceStore &store_;
    terrain::Terrain &m_terrain;

    EntityPool  m_entityPool;
    GameType    m_gameType;

    IInputMgr&  m_input;
    dj::Dj&     m_dj;

    v2f m_playerStartPosition;

    terrain::TerrainDrawer m_terrainDrawer;

    Camera cam;

    std::list<Entity*>::iterator it;

    int rings = 0;
    int score = 0;
    int time = 0;
    int tick = 0;
    bool isTimeStopped = false;
    bool isFadeOut = false;
    bool isFadeDeath = false;

    bool playerDied = false;

    float ringFrame;

    bool end;

    uint8_t fade;

private:
    void drawHud();
    void createZoneSpecific();
    void updateLevelSpecific();
    
    void createSonic1LayeringObjects();

};