#ifndef OS1R_TITLESCREENSCENE_H
#define OS1R_TITLESCREENSCENE_H

#include "engine/core/game_enviroment/Scene.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "sonic/entities/TitleMenuEntity.h"
#include "engine/sfml_game_environment/SfmlGameEnvironment.h"

#include "engine/core/DeprecatedGameEnv.h"
#include <memory>

class TitleScreenScene : public Scene {
public:
    explicit TitleScreenScene(DeprecatedGameEnvironment &de, ResourceStore &store, artist_api::Artist &artist, resource_store::TextureLoader &loader)
        : titleScreenDeprecated_(artist, loader), deprEnv_(de), store_(store), artist_(artist), loader_(loader) {}

    void onStart(const SceneStartContext &ctx) override {
        ctx.entityPool.instantiate(
            std::make_unique<TitleMenuEntity>(titleScreenDeprecated_,store_,artist_));

        texTitleBg_ = loader_.loadFromFile(
            "content/textures/texTitleBg.png");
    }

    void onUpdate(const SceneUpdateContext &ctx) override {}

    void onDraw(const SceneDrawContext &ctx) override {
        ctx.artist.drawSprite(
            artist_api::Sprite{.texture = *texTitleBg_,
                               .rect = {.width = 427, .height = 240}},
            {});
    }

private:
    TitleScreen titleScreenDeprecated_;
    DeprecatedGameEnvironment &deprEnv_;
    unique_ptr<artist_api::Texture> texTitleBg_;
    ResourceStore &store_;
    artist_api::Artist &artist_;
    resource_store::TextureLoader &loader_;
};

#endif // OS1R_TITLESCREENSCENE_H
