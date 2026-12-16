#ifndef SONIC_ENTITIES_GENERAL_HUD_HPP_
#define SONIC_ENTITIES_GENERAL_HUD_HPP_

#include "engine/core/game_enviroment/ResourceStore.h"
#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/sprite.hpp"
#include "engine/core/game_enviroment/artist/texture.hpp"
#include "sonic/Camera.h"
#include "sonic/SonicResources.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/components/position.hpp"
#include <format>

class Hud : public Entity {
private:
    int &rings_;
    int &time_;
    int &score_;

    art::Artist &artist_;
    ResourceStore &store_;

public:
    Hud(int &rings, int &time, int &score, art::Artist &artist,
        ResourceStore &store)
        : Entity(Position::Null), rings_(rings), time_(time), score_(score),
          artist_(artist), store_(store) {}

    bool d_isInCamera(Camera &cam) override { return true; }

    void draw(Camera &cam) override {
        auto &hudTex =
            store_.get<art::Texture>(store_.map<SonicResources>().textures.hud);
        auto &artist = artist_;

        artist.drawSprite(
            art::Sprite{
                .texture = hudTex,
                .rect = {.x = 1, .y = 60, .width = 40, .height = 16},
            },
            {.x = 16, .y = 8});
        artist.drawSprite(
            art::Sprite{
                .texture = hudTex,
                .rect = {.x = 42, .y = 60, .width = 32, .height = 16},
            },
            {.x = 16, .y = 24});
        artist.drawSprite(
            art::Sprite{
                .texture = hudTex,
                .rect = {.x = 75, .y = 60, .width = 40, .height = 16},
            },
            {.x = 16, .y = 40});

        auto minutes = time_ / 60;
        auto seconds = time_ % 60;

        auto &font = store_.get<art::SpriteFont>(
            store_.map<SonicResources>().fonts.s1HudDigits);

        artist_.drawText(std::format("{:6d}", score_), {.x = 64, .y = 8}, font);
        artist_.drawText(std::format("{:d}:{:02d}", minutes, seconds),
                         {.x = 56, .y = 24}, font);
        artist_.drawText(std::format("{:3d}", rings_), {.x = 64, .y = 40},
                         font);
    }
};

#endif // SONIC_ENTITIES_GENERAL_HUD_HPP_