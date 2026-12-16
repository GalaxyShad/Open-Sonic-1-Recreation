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
#include "sonic/entities/general/hud.hpp"
#include "sonic/entities/general/level_special_eventor.hpp"
#include <format>
#include <cstdio>

void Level::create() {
    entPool_.create(new TitleCardSonic1(
        meta_.zoneName, meta_.actNumber, 427, entPool_, store_, artist_));

    entPool_.create(new LevelSpecialEventor(entPool_, artist_, trnDrawer_, cam_, dj_, trn_, store_, meta_.shortZoneName, meta_.actNumber));
    entPool_.create(new Hud(rings_, time_, score_, artist_, store_));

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

    auto [p, v] = entPool_
        .getWorld()
        .archPosVis_
        .next(plrStartPosition_, Visuals { animsSonic.bored.frames[0] });

    entPool_.create(new Player(
        p, artist_, animsSonic, entPool_.legacy_rawPool(), entPool_, cam_,
        trn_, input_, dj_, rings_, score_, store_, v));

    // Create camera
    auto screenSize = Size(427, 240);
    auto cameraPos =
        v2f(plrStartPosition_.x - (float)screenSize.width / 2,
            plrStartPosition_.y - (float)screenSize.height / 2);
    auto levelSize = trn_.getLayout().getSizeInPixels();

    cam_.create(cameraPos, Size(levelSize.x, levelSize.y),
               (gameType_ == GameType::SONIC_3K));

    entPool_.init();

    // Level Variables
    ringsFrame_ = 80.0; // Using for same animation to all rings

    tick_ = 0;
    rings_ = 0;

    isEnd_ = false;
    isTimeStopped_ = false;
    isFadeOut_ = false;
    isFadeDeath_ = false;
    fade_ = 0;

    GameLoopTicker::instance().reset();

    trnDrawer_.allowDrawingCollisions(true);
}




void Level::update() {

    if (!isFadeDeath_) {
        if (!isFadeOut_) {
            if (fade_ < 0xFF)
                fade_++;
        } else {
            if (fade_ > 0)
                fade_--;
            else
                isEnd_ = true;
        }
    }

    if (isFadeDeath_) {
        if (fade_ > 0)
            fade_--;
        else {
            score_ = 0;
            isPlrDied_ = true;
            return;
        }
    }

    entPool_.update();

    // Time count
    tick_++;

    if (!isTimeStopped_)
        time_ = tick_ / 60;

    GameLoopTicker::instance().tick();
}


void Level::draw() {
    cam_.update();

    // Terrain
    trnDrawer_.draw();

    // Entities
    entPool_.draw();

    auto& w = entPool_.getWorld();
    for (size_t i = 0; i < w.archPosVis_.pos.size(); i++) {
        auto& vis = w.archPosVis_.vis[i];

        auto pos = art::Vector2D<float> { 
            w.archPosVis_.pos[i].x - cam_.getPos().x, 
            w.archPosVis_.pos[i].y - cam_.getPos().y 
        };

        artist_.drawSprite(vis.sprite, pos, {
            .angle = vis.rotation.angle,
            .flipHorizontal = vis.flip.x,
        });
    }
}

void Level::free() {}