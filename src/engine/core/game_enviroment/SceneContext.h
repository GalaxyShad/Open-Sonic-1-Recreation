#ifndef OS1R_SCENECONTEXT_H
#define OS1R_SCENECONTEXT_H

#include "artist/Artist.h"
#include "InputMgr.h"
#include "ISceneDirector.h"
#include "EntityPool.h"

struct SceneStartContext {
    entity_v3::EntityPool& entityPool;
};

struct SceneUpdateContext {
    IInputMgr& input;
    ISceneDirector& sceneDirector;
};

struct SceneDrawContext {
    artist_api::Artist& artist;
};

struct SceneExitContext {

};

struct SceneContexts {
    SceneStartContext& start;
    SceneUpdateContext& update;
    SceneDrawContext& draw;
    SceneExitContext& exit;
};

#endif // OS1R_SCENECONTEXT_H
