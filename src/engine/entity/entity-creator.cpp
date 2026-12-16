#include "entity-creator.hpp"
#include "print"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "sonic/entities/general/Monitor.h"
#include "sonic/entities/general/Ring.h"
#include "sonic/entities/general/Spring.h"
#include "sonic/entities/sonic-1/enemies/buzzbomber.hpp"
#include "sonic/entities/sonic-1/enemies/chopper.hpp"
#include "sonic/entities/sonic-1/enemies/crabmeat.hpp"
#include "sonic/entities/sonic-1/enemies/motobug.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_stone.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_controller.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_column.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform_part.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_wall.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_stube.hpp"
#include "sonic/entities/sonic-1/ghz/sign_post.hpp"
#include "sonic/SonicResources.h"
#include <cstdio>


Entity* EntityCreatorSonic1::create(EntityPlacement entPlacement) {
    Entity* res = nullptr;

    // printf(
    //     "%s x=%d y=%d fv=%d fh=%d resp=%d args=%02X\n", 
    //     ObjectID_S1ToString((ObjectID_S1)entPlacement.objectId),
    //     entPlacement.x, entPlacement.y,
    //     entPlacement.flipVertical, entPlacement.flipHorizontal,
    //     entPlacement.shouldRespawn,
    //     entPlacement.additionalArgs
    // );

    if ((res = createGeneral(entPlacement))) return res;
    if ((res = createEnemies(entPlacement))) return res;
    if ((res = createOther(entPlacement)))   return res;
    
    // Placeholder
    auto& animIdle = store_.get<art::Animation>(store_.map<SonicResources>().animations.ring.idle);
    auto& animStars = store_.get<art::Animation>(store_.map<SonicResources>().animations.ring.stars);
    RingAnimations anims = {animIdle,animStars};

    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(
        v2f(entPlacement.x, entPlacement.y), 
        {.sprite = animIdle.frames[0]}
    );

    return new Ring(pos, vis, artist_, anims, m_entityList, m_terrain);
}

Entity* EntityCreatorSonic1::createGeneral(EntityPlacement eplc) {
    v2f position = v2f(eplc.x, eplc.y);
    
    switch ((ObjectID_S1)eplc.objectId) {
        case (ObjectID_S1::S1_RING): {
            uint8_t count = (eplc.additionalArgs & 0x0F);
            uint8_t direction = ((eplc.additionalArgs & 0xF0) >> 4);

            auto& animIdle = store_.get<art::Animation>(store_.map<SonicResources>().animations.ring.idle);
            auto& animStars = store_.get<art::Animation>(store_.map<SonicResources>().animations.ring.stars);
            RingAnimations anims = {animIdle,animStars};
            return Ring::CreateRow(
                m_entityList, 
                m_terrain,
                position,
                artist_,
                anims,
                count + 1,
                (-direction+1) * 90.0f, 
                8
            );
        }

        case (ObjectID_S1::S1_MONITOR): {
            auto& animMain = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.main);
            auto& animBroken = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.broken);
            auto& animNoise = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.noise);
            switch (eplc.additionalArgs) {
                case 0x02:{
                    auto& animIcon = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.icon.sonic);
                    MonitorAnimations anims = {animMain, animBroken, animNoise, animIcon};
                    return new Monitor(m_entityList.nextPos(position), artist_, anims, Monitor::M_LIVE);
                }
                case 0x03:{
                    auto& animIcon = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.icon.speedSneakers);
                    MonitorAnimations anims = {animMain, animBroken, animNoise, animIcon};
                    return new Monitor(m_entityList.nextPos(position), artist_, anims, Monitor::M_SPEED);
                }
                case 0x04:{
                    auto& animIcon = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.icon.shield);
                    MonitorAnimations anims = {animMain, animBroken, animNoise, animIcon};
                    return new Monitor(m_entityList.nextPos(position), artist_, anims, Monitor::M_SHIELD);
                }
                case 0x05:{
                    auto& animIcon = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.icon.invinsibility);
                    MonitorAnimations anims = {animMain, animBroken, animNoise, animIcon};
                    return new Monitor(m_entityList.nextPos(position), artist_, anims, Monitor::M_INVINCIBILITY);
                }
                case 0x06:{
                    auto& animIcon = store_.get<art::Animation>(store_.map<SonicResources>().animations.monitor.icon.ring);
                    MonitorAnimations anims = {animMain, animBroken, animNoise, animIcon};
                    return new Monitor(m_entityList.nextPos(position), artist_, anims, Monitor::M_RINGS);
                }
            }
        }



        case (ObjectID_S1::S1_SPRINGS): {
            uint8_t flagHorizontal = (eplc.additionalArgs & 0xF0) >> 4;
            uint8_t flagYellow = eplc.additionalArgs & 0x0F;

            auto& anim = store_.get<art::Animation>((flagYellow)
                ? store_.map<SonicResources>().animations.spring.yellow
                : store_.map<SonicResources>().animations.spring.red
            );
            
            auto& animExpand = store_.get<art::Animation>((flagYellow)
                ? store_.map<SonicResources>().animations.spring.yellowExpanded
                : store_.map<SonicResources>().animations.spring.redExpanded
            );
            SpringAnimations anims = {anim, animExpand};
            Spring::Rotation rotation = 
                (flagHorizontal) 
                    ? (eplc.flipHorizontal) ? Spring::R_LEFT : Spring::R_RIGHT
                    : (eplc.flipVertical)   ? Spring::R_DOWN : Spring::R_UP;
            
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(
                position, 
                {.sprite = animExpand.frames[0]}
            );

            return new Spring(pos, vis, artist_, anims, !flagYellow, rotation);
        }

        case (ObjectID_S1::S1_SPIKES): {
            // if ((eplc.additionalArgs & 0b00010000) == 0)
            auto& anim = store_.get<art::Animation>(store_.map<SonicResources>().animations.spikes);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = anim.frames[0]});
            return new Spikes(pos, vis, artist_, anim, eplc.additionalArgs, m_entityList);
        }

        // case (ObjectID_S1::S1_EGG_PRISON):{
        //     auto& animsEggman = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.eggman);
        //     auto& animsSpin = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.spin);
        //     auto& animsSonic = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.sonic);
        //     auto& animsStick = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.stick);
        //     SignPostAnimations anims = {animsEggman,animsSpin,animsSonic,animsStick};
        //     return new SignPost(m_entityList.nextPos(position),anims);
        // }

        case (ObjectID_S1::S1_END_OF_LEVEL_SIGNPOST):{
            auto& animsEggman = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.eggman);
            auto& animsSpin = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.spin);
            auto& animsSonic = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.sonic);
            auto& animsStick = store_.get<art::Animation>(store_.map<SonicResources>().animations.signPost.stick);
            SignPostAnimations anims = {animsEggman,animsSpin,animsSonic,animsStick};
            return new SignPost(m_entityList.nextPos(position),artist_,anims);
        }


        default: 
            return nullptr;
    }
}

Entity* EntityCreatorSonic1::createEnemies(EntityPlacement eplc) {
    v2f position = v2f(eplc.x, eplc.y);
      
    auto& animExplosion = store_.get<art::Animation>(store_.map<SonicResources>().animations.sfx.explosion);
    switch ((ObjectID_S1)eplc.objectId) {
        case (ObjectID_S1::S1_MOTOBUG_ENEMY): {
            auto& anim = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.motobug);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = anim.frames[0]});
            return new EnMotobug(pos, vis, artist_, anim, animExplosion, m_terrain);
        }

        case (ObjectID_S1::S1_CHOPPER): {
            auto& anim = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.chopper);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = anim.frames[0]});
            return new EnChopper(pos, vis, artist_, anim, animExplosion);
        }

        case (ObjectID_S1::S1_CRABMEAT): {
            auto& anim = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.crabmeat);
            auto& animBullet = store_.get<art::Animation>(store_.map<SonicResources>().animations.bulletRed);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = anim.frames[0]});
            return new EnCrab(pos, vis, artist_, anim, animExplosion, animBullet, m_entityList, m_terrain);
        }
        
        case (ObjectID_S1::S1_BUZZ_BOMBER):  {
            auto& animBody = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.buzzbomber.body);
            auto& animWings = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.buzzbomber.wings);
            auto& animTurbo = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.buzzbomber.turbo);
            auto& animFire = store_.get<art::Animation>(store_.map<SonicResources>().animations.enemies.buzzbomber.fire);
            auto& animBullet = store_.get<art::Animation>(store_.map<SonicResources>().animations.bulletYellow);
            EnBuzzAnimations anims = {animBody,animWings,animTurbo,animFire};
            return new EnBuzz(m_entityList.nextPos(position), artist_, anims, animExplosion, animBullet, m_entityList);
        }
        default: 
            return nullptr;
    }
}

Entity* EntityCreatorSonic1::createOther(EntityPlacement eplc) {
    v2f position = v2f(eplc.x, eplc.y);
    
    switch ((ObjectID_S1)eplc.objectId) {
        case (ObjectID_S1::S1_GHZ_BRIDGE):{
            auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.bridge);
            return new GimGHZ_BridgeController(m_entityList.nextPos(position), artist_, spr, eplc.additionalArgs, m_entityList);
        }
            
        case (ObjectID_S1::S1_PLATFORMS_GHZ_SLZ_SYZ): {
            switch (eplc.additionalArgs & 0x0F) {
                case 0x00:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, false, 0);
                }
                case 0x01:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, GimGHZ_Platform::DIR_LEFT, true);
                }
                case 0x02:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, GimGHZ_Platform::DIR_UP, true);
                }
                case 0x03:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, false, 0, true);
                } // Falls when stood on
                //case 0x04: break; // Falls immediately
                case 0x05:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, GimGHZ_Platform::DIR_RIGHT, true);
                }
                case 0x06:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, GimGHZ_Platform::DIR_DOWN, true);
                }
                //case 0x07: break; // x7: Rises when switch in high nybble is pressed
                //case 0x08: break; // x8: Rises immediately
                case 0x09:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, false, false);
                } // x9: Doesn't move
                //case 0x0A: break; // xA: Large - moves up and down
                //case 0x0B: break; // xB: Moves up and down slowly
                //case 0x0C: break; // xC: Moves up and down slowly
                default:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.platform);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Platform(pos, vis, artist_, spr, false, false);
                }
            }
        }
        
            
        case (ObjectID_S1::S1_COLLAPSING_LEDGE_FROM_GHZ):{
            auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.swingPlatform);
            return new GimGHZ_SlpPlatform(m_entityList.nextPos(position), artist_, spr, m_entityList, (bool)eplc.additionalArgs);
        }

        case (ObjectID_S1::S1_ZONE_SCENERY_OBJECT):{
            auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.bridgeColumn);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
            return new GimGhz_BridgeColumn(pos, vis, artist_, spr, (bool)eplc.flipHorizontal);
        }

        case (ObjectID_S1::S1_GHZ_PURPLE_ROCK):{
            auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.stone);
            auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
            return new GimGHZ_Stone(pos, vis, artist_, spr);
        }

        case (ObjectID_S1::S1_WALL_BARRIER_FROM_GHZ):{
            // std::print("{}   {} - {}\n",position.x, position.y,eplc.additionalArgs & 0x0F);
            switch (eplc.additionalArgs & 0x0F) {
                case 0x0:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.wallLeftWithShadow);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Wall(pos, vis, artist_, spr, eplc.additionalArgs & 0xF0);
                }
                case 0x1:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.wallLeft);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Wall(pos, vis, artist_, spr, eplc.additionalArgs & 0xF0);
                }
                case 0x2:{
                    auto& spr = store_.get<art::Sprite>(store_.map<SonicResources>().animations.sprites.greenHillZone.wallRight);
                    auto [pos, vis] = m_entityList.getWorld().archPosVis_.next(position, {.sprite = spr});
                    return new GimGHZ_Wall(pos, vis, artist_, spr, eplc.additionalArgs & 0xF0);
                }
            }
        }

        default:
            return nullptr;
    }
}
