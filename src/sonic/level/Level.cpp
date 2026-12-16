#include "Level.h"

#include "LevelInformer.h"
#include "engine/core/game_enviroment/ResourceStore.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "engine/core/game_enviroment/artist/color.hpp"
#include "engine/core/game_enviroment/artist/SpriteFont.h"
#include "engine/core/game_enviroment/artist/vector2d.hpp"
#include "engine/entity/entity-creator.hpp"
#include "engine/game-loop-ticker.h"
#include "sonic/SonicResources.h"
#include "sonic/entities/background.hpp"
#include "sonic/entities/components/visuals.hpp"
#include "sonic/entities/Player.h"
#include "sonic/entities/general/level_special_eventor.hpp"
#include <format>
#include <cstdio>

void Level::create() {
    m_entityPool.create(new TitleCardSonic1(
        meta_.zoneName, meta_.actNumber, 427, m_entityPool, store_, artist_));

    m_entityPool.create(new LevelSpecialEventor(m_entityPool, artist_, m_terrainDrawer, cam, m_dj, m_terrain, store_, meta_.shortZoneName, meta_.actNumber));

    // Create player
    PlayerAnimations animsSonic = {
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.idle),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.boredStart),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.bored),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.walk),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.run),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.dash),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.sit),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.roll),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.skidStart),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.skid),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.hurt),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.die),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.push),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.lookUp),

        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.spring),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.sonic.fall),

        
        
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n10),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n100),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n200),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n500),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n1_000),
        store_.get<art::Animation>(store_.map<SonicResources>().animations.killScore.n10_000),
    };

    // auto &animStore = st.map<SonicResources>().animations.sonic;

    auto [p, v] = m_entityPool
        .getWorld()
        .archPosVis_
        .next(m_playerStartPosition, Visuals { animsSonic.bored.frames[0] });

    m_entityPool.create(new Player(
        p, artist_, animsSonic, m_entityPool.legacy_rawPool(), m_entityPool, cam,
        m_terrain, m_input, m_dj, rings, score, store_, v));

    // Create camera
    auto screenSize = Size(427, 240);
    auto cameraPos =
        v2f(m_playerStartPosition.x - (float)screenSize.width / 2,
            m_playerStartPosition.y - (float)screenSize.height / 2);
    auto levelSize = m_terrain.getLayout().getSizeInPixels();

    cam.create(cameraPos, Size(levelSize.x, levelSize.y),
               (m_gameType == GameType::SONIC_3K));

    m_entityPool.init();

    // Level Variables
    ringFrame = 80.0; // Using for same animation to all rings

    tick = 0;
    rings = 0;

    end = false;
    isTimeStopped = false;
    isFadeOut = false;
    isFadeDeath = false;
    fade = 0;

    GameLoopTicker::instance().reset();

    m_terrainDrawer.allowDrawingCollisions(true);
}




void Level::update() {

    if (!isFadeDeath) {
        if (!isFadeOut) {
            if (fade < 0xFF)
                fade++;
        } else {
            if (fade > 0)
                fade--;
            else
                end = true;
        }
    }

    if (isFadeDeath) {
        if (fade > 0)
            fade--;
        else {
            score = 0;
            playerDied = true;
            return;
        }
    }

    m_entityPool.update();

    // Time count
    tick++;

    if (!isTimeStopped)
        time = tick / 60;

    GameLoopTicker::instance().tick();
}


void Level::draw() {
    cam.update();

    // bg.draw(cam, trn);

    // Terrain
    m_terrainDrawer.draw();

    // Entities
    m_entityPool.draw();

    auto& w = m_entityPool.getWorld();
    for (size_t i = 0; i < w.archPosVis_.pos.size(); i++) {
        auto& vis = w.archPosVis_.vis[i];

        auto pos = art::Vector2D<float> { 
            w.archPosVis_.pos[i].x - cam.getPos().x, 
            w.archPosVis_.pos[i].y - cam.getPos().y 
        };

        artist_.drawSprite(vis.sprite, pos, {
            .angle = vis.rotation.angle,
            .flipHorizontal = vis.flip.x,
        });
    }

    drawHud();
}

void Level::drawHud() {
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

    auto minutes = time / 60;
    auto seconds = time % 60;

    auto &font = store_.get<art::SpriteFont>(
        store_.map<SonicResources>().fonts.s1HudDigits);

    artist_.drawText(std::format("{:6d}", score), {.x = 64, .y = 8},
                               font);
    artist_.drawText(std::format("{:d}:{:02d}", minutes, seconds),
                               {.x = 56, .y = 24}, font);
    artist_.drawText(std::format("{:3d}", rings), {.x = 64, .y = 40},
                               font);
}

void Level::free() {}