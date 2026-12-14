#include "GameScene.h"

GameScene::GameScene(GameEnvironment &env, DeprecatedGameEnvironment &deprEnv, ResourceStore &store, art::Artist &artist, resource_store::TextureLoader &loader)
    : env_(env), deprEnv_(deprEnv), levelLoader_(env.input(), deprEnv.dj_, store, artist, loader), artist_(artist), loader_(loader) {}
