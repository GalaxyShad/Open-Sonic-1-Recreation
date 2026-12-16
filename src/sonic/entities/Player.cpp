#include "Player.h"
#include "Entity.h"
#include "Player.h"
#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/ResourceStore.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "engine/core/game_enviroment/artist/SpriteFont.h"
#include "general/Sfx.h"
#include "sonic/entities/components/visuals.hpp"
#include "sonic/entities/general/Enemy.h"
#include "sonic/entities/general/LayerSwitcher.h"
#include "sonic/entities/general/Monitor.h"
#include "sonic/entities/general/Spikes.h"
#include "sonic/entities/general/Spring.h"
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
#include "sonic/player/player-sensor.hpp"

#include "sonic/SonicResources.h"
#include "sonic/player/player-state-jump.hpp"
#include "sonic/player/player-state-machine.hpp"
#include "sonic/player/player-state-normal.hpp"

void Player::onHitboxCollision(Entity &entity) {
    if (entity.d_getType() == TYPE_RING) {
        rings++;
        dj_.playSound(sndRing_);
        m_entityPool.destroy(entity);
    }
}

// === public === //
void Player::init() {
    dv_hitBoxSize = v2f(20, 40);
    animator_.setSpeed(0);
    standOn = nullptr;

    PlayerStateNormalAnimations animsStateNormal = {.idle = anims_.idle,
                                                    .boredStart =
                                                        anims_.boredStart,
                                                    .bored = anims_.bored,
                                                    .walk = anims_.walk,
                                                    .run = anims_.run,
                                                    .dash = anims_.dash,
                                                    .sit = anims_.sit,
                                                    .push = anims_.push,
                                                    .lookUp = anims_.lookUp};
    PlayerStateJumpAnimations animsStateJump = {anims_.roll};
    PlayerStateRollAnimations animsStateRoll = {anims_.roll};
    PlayerStateSkidAnimations animsStateSkid = {anims_.skidStart, anims_.skid};
    PlayerStateSpindashCDAnimations animsStateDash = {anims_.dash};
    PlayerStateSpringAnimations animsStateSpring = {anims_.spring, anims_.fall};
    PlayerStateHurtAnimations animsStateHurt = {anims_.hurt};
    PlayerStateDieAnimations animsStateDie = {anims_.die};

    m_stateMachine.add(
        new PlayerStateNormal(m_props, animsStateNormal, animator_, sndSkid_));
    m_stateMachine.add(
        new PlayerStateJump(m_props, animsStateJump, animator_, sndJump_, 6.5));
    m_stateMachine.add(
        new PlayerStateRoll(m_props, animsStateRoll, animator_, sndRoll_));
    m_stateMachine.add(
        new PlayerStateSkid(m_props, animsStateSkid, animator_, sndSkid_));
    m_stateMachine.add(new PlayerStateSpindashCD(m_props, animsStateDash,
                                                 animator_, sndRoll_));
    m_stateMachine.add(
        new PlayerStateSpring(m_props, animsStateSpring, animator_));
    m_stateMachine.add(
        new PlayerStateHurt(m_props, animsStateHurt, animator_, sndRingLoss_));
    m_stateMachine.add(
        new PlayerStateDie(m_props, animsStateDie, animator_, sndRingLoss_));

    m_collider.onLanding(
        [this](HexAngle hexAngle) { m_stateMachine.pushLanding(); });
}

void Player::d_update() {
    m_stateMachine.update();

    m_collider.setRadius(m_stateMachine.isCurling() ? v2i(7, 14) : v2i(9, 19));

    movement();
    if (!debug)
        m_collider.update();
    angle = m_collider.getAngle().degrees();

    gameplay();
    animation();
    animator_.tick();

    terrainCollision(cam);
    moveCam(cam);
    entitiesCollision(entities, cam);
}

void Player::draw(Camera &cam) {

    // Animation angle
    if (animAngle == 360)
        animAngle = 0;

    if (invicTimer == 0 || (invicTimer > 0 && invicTimer % 8 >= 4) ||
        m_stateMachine.currentId() == PlayerStateID::HURT) {
        // cam.draw(dv_anim, dv_pos, anim8Angle, animFlip, false);
        auto &spr = animator_.getCurrentFrame();

        visuals_.sprite = spr;
        visuals_.flip.x = animFlip;
        visuals_.rotation = Rotation::fromDegrees(anim8Angle);
    }

    char dbInfo[128];
    snprintf(dbInfo, 127,
             "position: %4.2f %4.2f\n"
             "spd:      %2.2f %2.2f\n"
             "angle:    %X(%4f)\n"
             "flr mode: %d\n"
             "action:   %d\n"
             "ground    %d\n"
             "debug     %d\n",
             dv_pos.x, dv_pos.y, spd.x, spd.y, m_collider.getAngle().hex,
             m_collider.getAngle().degrees(), m_collider.getMode(),
             m_stateMachine.currentId(), m_collider.isGrounded(), debug);

    auto fontResourceId = store_.map<SonicResources>().fonts.general;
    auto &font = store_.get<art::SpriteFont>(fontResourceId);

    artist_.drawText(dbInfo, {.x = 427 - 256.f, .y = 8}, font);

    m_collider.draw(cam);
}

void Player::moveCam(Camera &cam) {
    if (m_stateMachine.currentId() == PlayerStateID::DIE)
        return;

    if (camLagTimer > 0) {
        camLagTimer--;
        return;
    }

    Size scrSize = cam.getSize();

    float _x = dv_pos.x - (float)scrSize.width / 2;
    float _y = (dv_pos.y - shiftY) - (float)scrSize.height / 2;

    v2f camPos = cam.getPos();

    float _leftBorder = camPos.x - 16;
    float _rightBorder = camPos.x;
    float _topBorder = camPos.y - 32;
    float _bottomBorder = camPos.y + 32;

    if (!endLv) {
        if (_x < _leftBorder)
            camPos.x -= fmin(_leftBorder - _x, 16.0);
        else if (_x > _rightBorder)
            camPos.x += fmin(_x - _rightBorder, 16.0);
    }

    if (m_collider.isGrounded()) {
        if (fabs(spd.y) > 6.0)
            camPos.y += fmin(fmax(_y - camPos.y, -16.0), 16.0);
        else
            camPos.y += fmin(fmax(_y - camPos.y, -6.0), 6.0);
    } else {
        if (_y < _topBorder)
            camPos.y -= fmin(_topBorder - _y, 16.0);
        else if (_y > _bottomBorder)
            camPos.y += fmin(_y - _bottomBorder, 16.0);
    }

    // cam.setPos(camPos);
    cam.setPos(v2f(camPos.x, camPos.y));
}

void Player::terrainCollision(Camera &cam) {
    if (debug)
        return;

    if (dv_pos.y + 20 > cam.getBottomBorder() && !cam.isFree()) {
        m_stateMachine.changeTo(PlayerStateID::DIE);
    }

    if (m_stateMachine.currentId() == PlayerStateID::DIE) {
        if (dv_pos.y + 20 > cam.getBottomBorder() + 40)
            dead = true;

        return;
    }

    if (endLv) {
        if (dv_pos.x < cam.getPos().x && spd.x < 0) {
            dv_pos.x = cam.getPos().x;
            gsp = 0;
            spd.x = 0;
        } else if (dv_pos.x > cam.getPos().x + cam.getSize().width &&
                   spd.x > 0) {
            dv_pos.x = cam.getPos().x + cam.getSize().width;
            gsp = 0;
            spd.x = 0;
        }
    }

    // ===== Gravity ===== //
    if (!m_collider.isGrounded()) {
        angle = 0.0;

        // Air drug
        if (!m_collider.isGrounded() && spd.y < 0.0 && spd.y > -4.0)
            spd.x -= (int(spd.x) / 0.125) / 256;

        if (spd.y < 16.0) {
            // TODO
            if (m_stateMachine.currentId() != PlayerStateID::HURT)
                spd.y += PL_GRAV;
            else
                spd.y += 0.21875;
        }
    }

    // === Fall if doesnt have enough speed ===
    // if (m_collider.isGrounded() && (fabs(gsp) < 2.5) && (flrMode !=
    // FlrMode::FLOOR)) {
    //     if (angle >= 90.0 && angle <= 270.0) {
    //         flrMode = FlrMode::FLOOR;
    //         m_collider.isGrounded() = false;
    //         angle = 0;
    //         isFalling = true;
    //         gsp = 0.0;
    //     }
    //     horizontalLockTimer = 30;
    // }

    // TODO Wha?
    if (!m_stateMachine.isCurling())
        enemyCombo = 0;
}

// TODO Make better system
void Player::entitiesCollision(std::list<Entity *> &entities, Camera &cam) {
    if (debug)
        return;

    if (m_stateMachine.currentId() == PlayerStateID::DIE)
        return;

    for (auto &it : entities) {
        auto &ent = *it;

        if (!ent.d_isInCamera(cam))
            continue;

        switch (ent.d_getType()) {
        case TYPE_SIGN_POST:        collisionSignPost(static_cast<SignPost &>(ent), entities, cam);            break;
        case TYPE_SPRING:           collisionSpring(static_cast<Spring &>(ent), entities, cam);            break;
        case TYPE_SPIKES:           collisionSpikes(static_cast<Spikes &>(ent), entities, cam);            break;
        case TYPE_ENEMY:            collisionEnemy(static_cast<Enemy &>(ent), entities, cam);               break;
        case TYPE_MONITOR:          collisionMonitor(static_cast<Monitor &>(ent), entities, cam);         break;
        case TYPE_LAYER_SWITCH:     collisionLayerSwitch(static_cast<LayerSwitcher &>(ent), entities,cam);     break;
        case TYPE_STUBE_CNTRL:      collisionSTube(static_cast<GimGHZ_STube &>(ent), entities, cam);        break;
        case TYPE_BRIDGE:           collisionBridge(static_cast<GimGHZ_Bridge &>(ent), entities, cam);     break;
        case TYPE_GHZ_SLP_PLATFORM: collisionSlope(static_cast<GimGHZ_SlpPlatform &>(ent), entities, cam);  break;
        }

        // Bullet
        if (ent.d_getType() == TYPE_BULLET) {
            if (d_collisionMain(*it)) {
                getHit(entities);
            }
        }

        // Collision Solid
        if (ent.d_isSolid() && ent.d_isLiving()) {
            if (d_collisionRight(*it) && spd.x > 0.0) {
                dv_pos.x = ent.d_getPos().x - ent.d_getHitBoxSize().x / 2 -
                           dv_hitBoxSize.x / 2;
                spd.x = 0.0;
                gsp = 0.0;
            }
            if (d_collisionLeft(*it) && spd.x < 0.0) {
                dv_pos.x = ent.d_getPos().x + ent.d_getHitBoxSize().x / 2 +
                           dv_hitBoxSize.x / 2;
                spd.x = 0.0;
                gsp = 0.0;
            }

            if (d_collisionTop(*it) && spd.y < 0.0) {
                dv_pos.y = ent.d_getPos().y + ent.d_getHitBoxSize().y / 2 +
                           dv_hitBoxSize.y / 2;
                spd.y = 0.0;
                gsp = 0.0;
            }
        }

        // Platform
        if (ent.d_isPlatform() && ent.d_isLiving()) {
            if (((d_collisionBottomPlatform(*it, 12) &&
                  m_collider.isGrounded() && spd.y >= 0) ||
                 (d_collisionBottomPlatform(*it, 1) &&
                  !m_collider.isGrounded())) &&
                spd.y >= 0) {
                if (ent.d_isPlatPushUp())
                    dv_pos.y = ent.d_getPos().y - ent.d_getHitBoxSize().y / 2 -
                               dv_hitBoxSize.y / 2;

                if (!standOnObj) {
                    standOnObj = true;
                    standOn = it;

                    // if (action == ACT_ROLL)
                    // action = ACT_NORMAL;

                    gsp = spd.x;
                }

                if (ent.d_getType() == TYPE_PLATFORM) {
                    GimGHZ_Platform *plt = (GimGHZ_Platform *)it;

                    if (plt->isCanFall())
                        plt->setFalling(true);
                    if (plt->getDir() < 2)
                        dv_pos.x += plt->getSpd();
                }
            }
        }
    }

    if (standOn) {
        if (standOn->d_isLiving()) {
            if (!d_collisionBottomPlatform(*standOn, 12) || spd.y < 0) {
                standOnObj = false;
                standOn = nullptr;
            }
        } else {
            standOn = nullptr;
        }
    }
}

// === private === //
void Player::movement() {
    if (m_stateMachine.currentId() == PlayerStateID::DIE)
        return;

    if (dv_pos.x - 9 < 0 && spd.x < 0) {
        dv_pos.x = 9;
        gsp = 0;
        spd.x = 0;
    }

    if (m_collider.isGrounded()) {
        if ((m_collider.getMode() == PlayerSensorMode::FLOOR && gsp != 0) ||
            (m_collider.getMode() != PlayerSensorMode::FLOOR)) {
            if (m_stateMachine.currentId() != PlayerStateID::ROLL) {
                gsp -= PL_SLP * sinf(radians(angle));
            } else {
                if (sign(gsp) == sign(sinf(radians(angle))))
                    gsp -= PL_SLP_ROLL_UP * sinf(radians(angle));
                else
                    gsp -= PL_SLP_ROLL_DOWN * sinf(radians(angle));
            }
        }
        spd.x = gsp * cosf(radians(angle));
        spd.y = gsp * -sinf(radians(angle));
    }

    dv_pos.x += spd.x;
    dv_pos.y += spd.y;

    if (input.isKeyDebug() && !isDebugPressed) {
        debug = !debug;
        isDebugPressed = true;
    } else if (!input.isKeyDebug()) {
        isDebugPressed = false;
    }

    if (debug) {

        if (input.isKeyLeft())
            spd.x -= PL_AIR;
        else if (input.isKeyRight())
            spd.x += PL_AIR;
        else
            spd.x = 0;

        if (input.isKeyUp())
            spd.y -= PL_AIR;
        else if (input.isKeyDown())
            spd.y += PL_AIR;
        else
            spd.y = 0;

        return;
    }

    if (m_collider.isGrounded()) {
        if (m_stateMachine.currentId() != PlayerStateID::ROLL) {
            if (input.isKeyRight() && !input.isKeyLeft() && canHorMove) {
                if (gsp < 0.0)
                    gsp += PL_DEC;
                else if (gsp < PL_TOP)
                    gsp += PL_ACC;
            } else if (input.isKeyLeft() && !input.isKeyRight() && canHorMove) {
                if (gsp > 0.0)
                    gsp -= PL_DEC;
                else if (gsp > -PL_TOP)
                    gsp -= PL_ACC;
            } else {
                gsp -= fmin(fabs(gsp), PL_FRC) * float(fsign(gsp));
            }
        } else {
            if (input.isKeyRight() && !input.isKeyLeft() && canHorMove) {
                if (gsp < 0.0)
                    gsp += PL_DEC_ROLL;
            } else if (input.isKeyLeft() && !input.isKeyRight() && canHorMove) {
                if (gsp > 0.0)
                    gsp -= PL_DEC_ROLL;
            }
            gsp -= fmin(fabs(gsp), PL_FRC_ROLL) * float(fsign(gsp));
        }
    } else {
        if ((input.isKeyRight()) && (spd.x < PL_TOP) && canHorMove)
            spd.x += PL_AIR;
        else if ((input.isKeyLeft()) && (spd.x > -PL_TOP) && canHorMove)
            spd.x -= PL_AIR;
    }
}

void Player::gameplay() {
    if (debug)
        return;

    if (m_stateMachine.currentId() == PlayerStateID::DIE)
        return;

    // invincibility Timer
    if (invicTimer > 0 && m_stateMachine.currentId() != PlayerStateID::HURT)
        invicTimer--;
    if (ringTimer > 0)
        ringTimer--;

    // Hor lock timer
    if (horizontalLockTimer > -1) {
        // if (horizontalLockTimer == 0)
        //     canHorMove = true;
        // else
        //     canHorMove = false;

        horizontalLockTimer--;
    }

    // S Tube
    if (sTube) {
        m_stateMachine.changeTo(PlayerStateID::ROLL);

        if (gsp == 0.0) {
            gsp = (!animFlip) ? 2.0 : -2.0;
        }
    }

    // === Jump ===
    if (input.isKeyAction() && m_collider.isGrounded() && !sTube &&
        m_collider.isPlayerCanJump()) {
        m_stateMachine.changeTo(PlayerStateID::JUMP);
    }

    // Shift y pos and change m_collider.isGrounded() sensor width when player
    // is rolling
    if (m_stateMachine.isCurling()) {
        dv_hitBoxSize = v2f(20, 30);
        shiftY = 5;
    } else {
        dv_hitBoxSize = v2f(20, 40);
        shiftY = 0;
    }
}

void Player::animation() {
    // Animation angle
    if (m_collider.isGrounded()) {
        if (!m_stateMachine.isCurling() && (abs(gsp) > 0))
            animAngle = angle;
        else
            animAngle = 0.0;
    } else {
        if (animAngle != 0 &&
            m_stateMachine.currentId() != PlayerStateID::JUMP) {
            if (animAngle > 180.0)
                animAngle += 4.0;
            else
                animAngle -= 4.0;

            if (animAngle > 360.0)
                animAngle = 0.0;
            else if (animAngle < 0.0)
                animAngle = 0.0;
        } else {
            animAngle = 0;
        }
    }

    // Transform Angle
    diaAnim = false;
    if (animAngle > 337.5 || animAngle <= 22.5) {
        anim8Angle = 0;
    } else if (animAngle > 22.5 && animAngle <= 67.5) {
        if (!animFlip)
            anim8Angle = 0;
        else
            anim8Angle = 270;
        diaAnim = true;
    } else if (animAngle > 67.5 && animAngle <= 112.5) {
        anim8Angle = 270;
    } else if (animAngle > 112.5 && animAngle <= 157.5) {
        if (!animFlip)
            anim8Angle = 270;
        else
            anim8Angle = 180;
        diaAnim = true;
    } else if (animAngle > 157.5 && animAngle <= 202.5) {
        anim8Angle = 180;
    } else if (animAngle > 202.5 && animAngle <= 247.5) {
        if (!animFlip)
            anim8Angle = 180;
        else
            anim8Angle = 90;
        diaAnim = true;
    } else if (animAngle > 247.5 && animAngle <= 292.5) {
        anim8Angle = 90;
    } else if (animAngle > 292.5 && animAngle <= 337.5) {
        if (!animFlip)
            anim8Angle = 90;
        else
            anim8Angle = 0;
        diaAnim = true;
    }

    // Set sprite direction
    if (m_collider.isGrounded() &&
        m_stateMachine.currentId() != PlayerStateID::ROLL) {
        if ((gsp < 0.0) && (input.isKeyLeft()))
            animFlip = true;
        else if ((gsp > 0.0) && (input.isKeyRight()))
            animFlip = false;
    } else {
        if (input.isKeyLeft())
            animFlip = true;
        else if (input.isKeyRight())
            animFlip = false;
    }
}

void Player::getHit(std::list<Entity *> &entities) {
    if (m_stateMachine.currentId() == PlayerStateID::HURT || invicTimer > 0)
        return;

    if (rings != 0) {
        ringTimer = 64;
        m_collider.forceToAir();
        invicTimer = 120;

        m_stateMachine.changeTo(PlayerStateID::HURT);

        // Rings
        int t = 0;
        float _angle = 101.25f;
        bool _n = false;
        float _spd = 4.0;
        int _h = 1;
        while (t < rings && t < 32) {
            // TODO
            // Ring* r = new Ring(pos, *trn, float(cosf(radians(_angle)) * _spd
            // * _h),
            //     float(-sinf(radians(_angle)) * _spd));
            // r->create();
            // entities.push_back(r);
            _h *= -1;
            if (_n)
                _angle += 22.5f;
            _n = !_n;
            t++;
            if (t == 16) {
                _spd = 2;
                _angle = 101.25;
            }
        }
        rings = 0;

        dj_.playSound(sndRingLoss_);
    } else {
        m_stateMachine.changeTo(PlayerStateID::DIE);
    }
}
void Player::collisionSignPost(SignPost &sp, std::list<Entity *> &entities,
                               Camera &cam) {
    v2f entPos = sp.d_getPos();

    if (dv_pos.x >= sp.d_getPos().x && !endLv) {
        cam.setRightBorder(sp.d_getPos().x + (float)cam.getSize().width / 2);
        cam.setBottomBorder(sp.d_getPos().y + (float)cam.getSize().height / 2);

        endLv = true;
    } else if (endLv) {
        sp.setAnim(true);
    }
}
void Player::collisionSpring(Spring &spring, std::list<Entity *> &entities,
                             Camera &cam) {
    switch (spring.getRotation()) {
    case Spring::R_UP:
        if (!d_collisionBottom(spring, 2))
            break;

        m_stateMachine.changeTo(PlayerStateID::SPRING);

        spd.y = -(spring.isRed() ? 16 : 10);
        spring.doAnim();
        dj_.playSound(sndSpring_);
        break;
    case Spring::R_DOWN:
        if (!d_collisionTop(spring, 2))
            break;

        m_stateMachine.changeTo(PlayerStateID::SPRING);

        spd.y = +(spring.isRed() ? 16 : 10);
        spring.doAnim();
        dj_.playSound(sndSpring_);
        break;
    case Spring::R_LEFT:
        if (!d_collisionRight(spring) || spd.x <= 0)
            break;
        spd.x = -(spring.isRed() ? 16 : 10);
        gsp = -(spring.isRed() ? 16 : 10);
        spring.doAnim();
        dj_.playSound(sndSpring_);
        break;
    case Spring::R_RIGHT:
        if (!d_collisionLeft(spring) || spd.x >= 0)
            break;
        spd.x = (spring.isRed() ? 16 : 10);
        gsp = (spring.isRed() ? 16 : 10);
        spring.doAnim();
        dj_.playSound(sndSpring_);
        break;
    }
}
void Player::collisionSpikes(Spikes &spikes, std::list<Entity *> &entities,
                             Camera &cam) {
    if (d_collisionBottom(spikes, 2)) {
        getHit(entities);
    }
}
void Player::collisionEnemy(Enemy &enemy, std::list<Entity *> &entities,
                            Camera &cam) {
    if (d_collisionMain(enemy)) {
        if (m_stateMachine.isCurling()) {
            if (!m_collider.isGrounded()) {
                if (spd.y > 0) {
                    spd.y *= -1;
                } else {
                    spd.y -= sign(spd.y);
                }
            }

            enemy.d_destroy();

            auto &animExplosion = store_.get<art::Animation>(
                store_.map<SonicResources>().animations.sfx.explosion);
            auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(enemy.d_getPos(), {.sprite = animExplosion.frames[0]});
            entities.push_back(new SingleAnimationEffect(
                pos, vis, artist_,
                animExplosion, m_entityPool));

            enemyCombo++;
            switch (enemyCombo) {
            case 1: {
                score += 100;
                auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(enemy.d_getPos(), {.sprite = anims_.n100.frames[0]});
                entities.push_back(
                    new EnemyScore(pos, vis, artist_, anims_.n100,
                                   (EnemyScore::Points)(enemyCombo - 1)));
                break;
            }
            case 2: {
                score += 200;
                auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(enemy.d_getPos(), {.sprite = anims_.n200.frames[0]});
                entities.push_back(
                    new EnemyScore(pos, vis, artist_, anims_.n200,
                                   (EnemyScore::Points)(enemyCombo - 1)));
                break;
            }
            case 3: {
                score += 500;
                auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(enemy.d_getPos(), {.sprite = anims_.n500.frames[0]});
                entities.push_back(
                    new EnemyScore(pos, vis, artist_, anims_.n500,
                                   (EnemyScore::Points)(enemyCombo - 1)));
                break;
            }
            default: {
                score += 1000;
                auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(enemy.d_getPos(), {.sprite = anims_.n1_000.frames[0]});
                entities.push_back(
                    new EnemyScore(pos, vis, artist_, anims_.n1_000,
                                   (EnemyScore::Points)(enemyCombo - 1)));
                break;
            }
            }

            dj_.playSound(sndDestroy_);
        } else {
            getHit(entities);
        }
    }
}
void Player::collisionMonitor(Monitor &monitor, std::list<Entity *> &entities,
                              Camera &cam) {
    if (d_collisionMain(monitor) && spd.y >= 0 && m_stateMachine.isCurling()) {
        if (!m_collider.isGrounded()) {
            if (spd.y > 0) {
                spd.y *= -1;
            } else {
                spd.y -= sign(spd.y);
            }
        }

        switch (monitor.getItem()) {
        case Monitor::M_RINGS:
            dj_.playSound(sndRing_);
            rings += 10;
            break;
        case Monitor::M_SHIELD:
            dj_.playSound(sndShield_);
            break;
        case Monitor::M_INVINCIBILITY:
            break;
        case Monitor::M_SPEED:
            break;
        case Monitor::M_LIVE:
            break;
        }

        entities.push_back(new BrokenMonitor(m_entityPool.nextPos(monitor.d_getPos()), artist_,
                                             monitor.getAnimationBroken()));

        auto &animExplosion = store_.get<art::Animation>(
            store_.map<SonicResources>().animations.sfx.explosion);
        auto [pos, vis] = m_entityPool.getWorld().archPosVis_.next(monitor.d_getPos(), {.sprite = animExplosion.frames[0]});
        entities.push_back(new SingleAnimationEffect(
            pos, vis, artist_, animExplosion, m_entityPool));

        entities.push_back(new MonitorIcon(m_entityPool.nextPos(monitor.d_getPos()), artist_,
                                           monitor.getAnimationIcon(),
                                           monitor.getItem()));

        monitor.d_destroy();

        dj_.playSound(sndDestroy_);
    }
}

void Player::collisionLayerSwitch(LayerSwitcher &ls,
                                  std::list<Entity *> &entities, Camera &cam) {
    if (d_collisionMain(ls) && m_collider.isGrounded()) {
        if (ls.getMode() == 0 && spd.x > 0) {
            m_collider.setLayer(terrain::TerrainLayer::NORMAL);
        } else if (ls.getMode() == 1 && spd.x < 0) {
            m_collider.setLayer(terrain::TerrainLayer::ALTERNATE);
        } else if (ls.getMode() == 2 && spd.x > 0) {
            m_collider.setLayer(terrain::TerrainLayer::NORMAL);
        } else if (ls.getMode() == 2 && spd.x < 0) {
            m_collider.setLayer(terrain::TerrainLayer::ALTERNATE);
        }
    }
}

void Player::collisionSlope(GimGHZ_SlpPlatform &slope,
                            std::list<Entity *> &entities, Camera &cam) {
    if (((d_collisionBottom(slope, 12) && m_collider.isGrounded()) ||
         (d_collisionBottom(slope, 1) && !m_collider.isGrounded())) &&
        spd.y >= 0 && dv_pos.y < slope.d_getPos().y - 30) {
        int _x =
            dv_pos.x - (slope.d_getPos().x - (slope.d_getHitBoxSize().x / 2));
        dv_pos.y = slope.d_getPos().y - (slope.getHeight(_x)) - 22 -
                   dv_hitBoxSize.y / 2;
        if (!standOnObj) {
            standOnObj = true;
            standOn = &slope;
            gsp = spd.x;
        } else {
            slope.d_destroy();

            if (!slope.d_isLiving()) {
                standOnObj = false;
            }
        }

        if (!slope.d_isLiving()) {
            dj_.playSound(sndDestroy_);
        }
    }
}

void Player::collisionBridge(GimGHZ_Bridge &bridge,
                             std::list<Entity *> &entities, Camera &cam) {
    if ((!m_collider.isGrounded() && d_collisionBottom(bridge)) ||
        (m_collider.isGrounded() && d_collisionBottomPlatform(bridge, 14))) {
        bridge.setActive(true);
        dv_pos.y = ((bridge).getY()) - ((bridge).d_getHitBoxSize().y / 2) -
                   (dv_hitBoxSize.y / 2);

        if (!standOnObj) {
            standOn = &bridge;
            standOnObj = true;
            gsp = spd.x;
        }
    }
}

void Player::collisionSTube(GimGHZ_STube &stube, std::list<Entity *> &entities,
                            Camera &cam) {
    if (d_collisionMain(stube)) {
        if (stube.getMode() == 0) {
            if (gsp >= 0 || spd.x >= 0)
                sTube = true;
            else if (gsp < 0 && spd.x < 0)
                sTube = false;
        } else {
            if (gsp >= 0 || spd.x >= 0)
                sTube = false;
            else if (gsp < 0 && spd.x < 0)
                sTube = true;
        }

        if (m_stateMachine.currentId() != PlayerStateID::ROLL)
            dj_.playSound(sndRoll_);
    }
}
