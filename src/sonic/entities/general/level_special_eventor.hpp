#ifndef SONIC_ENTITIES_GENERAL_LEVEL_SPECIFICER_H_
#define SONIC_ENTITIES_GENERAL_LEVEL_SPECIFICER_H_

#include "engine/core/game_enviroment/ResourceStore.h"
#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/color.hpp"
#include "engine/core/game_enviroment/dj/Dj.h"
#include "engine/entity/entity-pool.hpp"
#include "sonic/Camera.h"
#include "sonic/SonicResources.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/background.hpp"
#include "sonic/entities/components/position.hpp"
#include "sonic/entities/general/LayerSwitcher.h"
#include "sonic/entities/sonic-1/ghz/ghz_stube.hpp"
#include "sonic/gametype.hpp"
#include "sonic/terrain/new-terrain.hpp"
#include "sonic/terrain/terrain-drawer.hpp"
#include <cstdint>
#include <string_view>

class LevelSpecialEventor : public Entity {
private:
    EntityPool &entPool_;
    terrain::Terrain &trn_;
    terrain::TerrainDrawer &trnDrawer_;
    ResourceStore &store_;
    art::Artist &artist_;
    Camera &cam_;
    dj::Dj &dj_;
    std::string_view zone_;
    GameType game_;
    int actNum_;

private:
    static auto fromMDColor(uint16_t mdcolor) {
        auto ggg0bbb0rrr0 = static_cast<u32>(mdcolor);

        auto r = (ggg0bbb0rrr0 >> 0u) & 0b1110u;
        auto b = (ggg0bbb0rrr0 >> 4u) & 0b1110u;
        auto g = (ggg0bbb0rrr0 >> 8u) & 0b1110u;

        return art::Color::fromRGB(r << 4u, g << 4u, b << 4u);
    }

    void createSonic1LayeringObjects() {
        auto &layout = trn_.getLayout();

        for (int i = 0; i < layout.getHeight(); i++) {
            for (int j = 0; j < layout.getWidth(); j++) {
                if (!layout.isLayeringChunk(j, i)) {
                    continue;
                }

                int x = j * layout.getChunksRadiusPixels();
                int y = i * layout.getChunksRadiusPixels();

                entPool_.create(new LayerSwitcher(
                    entPool_.nextPos(v2f(x + 128, y + 32)), v2f(16, 64), 2));
                entPool_.create(new LayerSwitcher(
                    entPool_.nextPos(v2f(x - 8, y + 128)), v2f(16, 256), 0));
                entPool_.create(new LayerSwitcher(
                    entPool_.nextPos(v2f(x + 264, y + 128)), v2f(16, 256), 1));
            }
        }
    }

    Background makeBackground() {
        Background bg(entPool_.nextPos(v2f(0, 0)), trnDrawer_);

        if (zone_ == "GHZ") {
            artist_.setBackgroundColor(fromMDColor(0x08E0));

            bg.create(0x3C, 3);
            bg.addLayer(0, 32, 0.001, 0.5);
            bg.addLayer(32, 16, 0.002, 0.25);
            bg.addLayer(48, 16, 0.003, 0.125);
            bg.addLayer(64, 48, 0.005);
            bg.addLayer(112, 40, 0.060);

            const int waterDiv = 8;
            for (int i = 0; i < 104 / waterDiv; i++) {
                bg.addLayer(152 + i * waterDiv, waterDiv,
                            0.060 + static_cast<float>(i) / 25.0);
            }

            return bg;
        }

        if (zone_ == "LZ") {
            artist_.setBackgroundColor(fromMDColor(0x0000));
            bg.create(0x32, 7);
        } else if (zone_ == "MZ") {
            artist_.setBackgroundColor(fromMDColor(0x00a0));
            bg.create(0x36, 2);
        } else if (zone_ == "SBZ") {
            artist_.setBackgroundColor(fromMDColor(0x6400));
            bg.create(0x34, 4);
        } else if (zone_ == "SLZ") {
            artist_.setBackgroundColor(fromMDColor(0x0000));
            bg.create(0x30, 1);
        } else if (zone_ == "SYZ") {
            artist_.setBackgroundColor(fromMDColor(0x6260));
            bg.create(0x3D, 2);
        }

        bg.addLayer(0, 256, 0.005);

        return bg;
    }

    void ghzStartup() {
        dj_.playMusic(store_.get<dj::Music>(
            store_.map<SonicResources>().music.greenHillZone));

        auto &layout = trn_.getLayout();

        for (int i = 0; i < layout.getHeight(); i++) {
            for (int j = 0; j < layout.getWidth(); j++) {
                uint8_t chunkId = layout.getChunkId(j, i);

                int x = j * layout.getChunksRadiusPixels();
                int y = i * layout.getChunksRadiusPixels();

                if (chunkId == 0x1F) {
                    entPool_.create(new GimGHZ_STube(
                        entPool_.nextPos(v2f(x + 8 + 8, y + 112)), 0));
                } else if (chunkId == 0x20) {
                    entPool_.create(new GimGHZ_STube(
                        entPool_.nextPos(v2f(x + 248 - 8, y + 112)), 1));
                }
            }
        }
    }

    void ghzEvents() {
        switch (actNum_) {
        case 1:
            cam_.setBottomBorder((cam_.getPos().x < 0x16D0) ? 1024 : 1280);
            return;
        case 2:
            cam_.setBottomBorder(
                (cam_.getPos().x > 0x0EE0 && cam_.getPos().x < 0x1580) ? 0x02E0
                                                                       : 1536);
            return;
        case 3:
            if (cam_.getPos().x > 0x1680) {
                cam_.setBottomBorder(0x0400);
            } else if (cam_.getPos().x < 0x0400) {
                cam_.setBottomBorder(0x03F0);
            } else {
                cam_.setBottomBorder(1536);
            }
            return;
        default:
            return;
        }
    }

public:
    LevelSpecialEventor(EntityPool &entPool, art::Artist &artist,
                   terrain::TerrainDrawer &trnDrawer, Camera &cam, dj::Dj &dj,
                   terrain::Terrain &trn, ResourceStore &store,
                   std::string_view shortZoneName, int actNum)
        : Entity(Position::Null), entPool_(entPool), trn_(trn),
          trnDrawer_(trnDrawer), store_(store), artist_(artist), cam_(cam),
          dj_(dj), zone_(shortZoneName), actNum_(actNum) {}

    void init() override {
        if (game_ == GameType::SONIC_1) {
            createSonic1LayeringObjects();
        }

        entPool_.create(new Background(makeBackground()));

        if (zone_ == "GHZ") {
            ghzStartup();
        }
    }

    void d_update() override {
        if (zone_ == "GHZ") {
            ghzEvents();
        }
    }

    bool d_isInCamera(Camera &cam) override {
        return true;
    }

    uint8_t d_getType() override { return TYPE_UNKNOWN; }
};

#endif // SONIC_ENTITIES_GENERAL_LEVEL_SPECIFICER_H_