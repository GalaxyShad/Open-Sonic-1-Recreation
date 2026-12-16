#pragma once

#include <memory>
#include <vector>

#include "engine/core/game_enviroment/artist/TextureLoader.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "engine/core/game_enviroment/artist/texture.hpp"
#include "engine/core/game_enviroment/dj/Dj.h"
#include "sonic/SonicResources.h"
#include "engine/entity/entity-creator.hpp"
#include "engine/entity/entity-placement.hpp"
#include "engine/entity/entity-pool.hpp"
#include "sonic/gametype.hpp"


#include "sonic/Camera.h"
#include "sonic/terrain/terrain-drawer.hpp"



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
        : trn_(terrain)
        , entPool_(cam_, store.get<art::Sprite>(store.map<SonicResources>().animations.sprites.greenHillZone.stone))
        , input_(input)
        , dj_(dj) 
        , gameType_(gameType)
        , plrStartPosition_(playerStartPosition)
        , trnDrawer_(cam_, trn_.getChunkStore(), trn_.getLayout(), 255, storeTile, std::move(texBlocks), artist, loader)
        , store_(store)
        , artist_(artist)
        , meta_(meta)
    {
        EntityCreatorSonic1 ec(entPool_, trn_, store, artist);
        
        for (auto& plc : entities) {
            entPool_.create(ec.create(plc));
        }
    }
    void create();
    void free();

    bool isPlayerDied() { return isPlrDied_; }
    bool isEnded() { return isEnd_; }

    void update();

    void draw();

    terrain::TerrainDrawer& getTerrainDrawer() { return trnDrawer_; } 

private:
    art::Artist &artist_;
    ResourceStore &store_;
    terrain::Terrain &trn_;

    EntityPool  entPool_;
    GameType    gameType_;

    IInputMgr&  input_;
    dj::Dj&     dj_;

    v2f plrStartPosition_;

    terrain::TerrainDrawer trnDrawer_;

    Camera cam_;

    int rings_ = 0;
    int score_ = 0;
    int time_ = 0;
    int tick_ = 0;
    bool isTimeStopped_ = false;
    bool isFadeOut_ = false;
    bool isFadeDeath_ = false;

    bool isPlrDied_ = false;

    float ringsFrame_;

    bool isEnd_;

    uint8_t fade_;
};