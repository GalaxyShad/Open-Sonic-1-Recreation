#pragma once

#include "engine/core/Audio.h"
#include "engine/core/GameMath.h"
#include "engine/core/Geometry.h"
#include "engine/core/Screen.h"
#include "engine/core/game_enviroment/InputMgr.h"

#include "level/Level.h"
#include "scenes/TitleScreen.h"
#include "engine/core/game_enviroment/EntityContext.h"
#include "engine/core/game_enviroment/EntityV3.h"
#include "engine/core/game_enviroment/SceneContext.h"
#include "entities/Entity.h"
#include "level/level-loader.hpp"
#include "engine/sfml_game_environment/SfmlGameEnvironment.h"

#include "entities/TitleMenuEntity.h"

#include "engine/core/game_enviroment/SceneDirector.h"

#include "engine/core/DeprecatedGameEnv.h"
#include "engine/core/game_enviroment/EntityPoolEventLoop.h"

#include "scenes/GameScene.h"
#include "scenes/TitleScreenScene.h"

#include "SonicResources.h"

using LoadResourcesFunction = std::function<std::unique_ptr<IStorableResource>(
    ResourceStore &, GameEnvironment &, DeprecatedGameEnvironment &)>;

class Game {
public:
    static int RunGameWithSfmlBackend(const LoadResourcesFunction &loadResFun);

private:
    Game(GameEnvironment &env, SfmlArtist &sfmlArtist,
         const LoadResourcesFunction &loadResourcesFun);

    void loop();

private:
    void gameLogicLoop();
    void drawLoop();

private:
    GameEnvironment &env_;

    Audio deprAudio_;
    DeprecatedGameEnvironment deprEnv_;

    entity_v3::EntityPoolEventLoop entityPoolEventLoop_;
    SceneDirector sceneDirector_;
    ResourceStore store_;
    artist_api::Artist &artist_;

private:
    // clang-format off

    entity_v3::InitContext entInitCtx_ = {};

    entity_v3::UpdateContext entUpdCtx_ = entity_v3::UpdateContext {
        .input = env_.input(), 
        .sceneDirector = sceneDirector_
    };

    entity_v3::DrawContext entDrawCtx_ = entity_v3::DrawContext {
        .artist = env_.artist(), 
    };

    entity_v3::Contexts entCtxs_ = entity_v3::Contexts {
        .init = entInitCtx_, 
        .draw = entDrawCtx_, 
        .update = entUpdCtx_
    };

    ///////////////////////////////
    ///////////////////////////////

    SceneStartContext sceneStartCtx_ = SceneStartContext {
        .entityPool = entityPoolEventLoop_.pool()
    };

    SceneUpdateContext sceneUpdateCtx_ = SceneUpdateContext {
        .sceneDirector = sceneDirector_,
        .input = env_.input()
    };

    SceneDrawContext sceneDrawCtx_ = SceneDrawContext {
        .artist = env_.artist()
    };

    SceneExitContext sceneExitCtx_ = SceneExitContext {};

    SceneContexts sceneCtxs_ = SceneContexts {
        .start = sceneStartCtx_,
        .update = sceneUpdateCtx_,
        .draw = sceneDrawCtx_,
        .exit = sceneExitCtx_
    };

    // clang-format on
};