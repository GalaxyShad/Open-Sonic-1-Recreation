#include "GameScene.h"

GameScene::GameScene(GameEnvironment &env, ResourceStore &store, art::Artist &artist, resource_store::TextureLoader &loader)
    : env_(env), levelLoader_(env.input(), env.dj(), store, artist, loader), artist_(artist), loader_(loader) {}
