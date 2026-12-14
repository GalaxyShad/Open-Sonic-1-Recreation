#pragma once

#include "components/visuals.hpp"

#include "engine/core/GameMath.h"
#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/InputMgr.h"
#include "engine/core/game_enviroment/ResourceStore.h"
#include "engine/core/game_enviroment/dj/Dj.h"
#include "sonic/SonicResources.h"

#include "sonic/Camera.h"

#include "Entity.h"

#include "Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/animation.hpp"
#include "engine/entity/entity-pool.hpp"
#include "sonic/entities/components/position.hpp"
#include "sonic/entities/general/Enemy.h"
#include "sonic/entities/general/LayerSwitcher.h"
#include "sonic/entities/general/Spikes.h"
#include "sonic/entities/general/Spring.h"
#include "sonic/entities/sonic-1/ghz/ghz_bridge.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_column.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_bridge_controller.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_slope_platform_part.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_stone.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_stube.hpp"
#include "sonic/entities/sonic-1/ghz/ghz_wall.hpp"
#include "sonic/entities/sonic-1/ghz/sign_post.hpp"
#include "sonic/player/player-collider.hpp"
#include "sonic/player/player-state-base.hpp"
#include "sonic/player/player-state-normal.hpp"
#include "sonic/terrain/new-terrain.hpp"
#include "sonic/terrain/terrain-sensor.hpp"

#include "sonic/entities/general/Monitor.h"
#include "sonic/entities/general/Ring.h"
#include "sonic/entities/general/Sfx.h"
#include "sonic/entities/sonic-1/object-ids-s1.hpp"

#include "sonic/player/player-collider.hpp"
#include "sonic/player/player-state-base.hpp"

// === Constants === //

// = physics =
// normal
#define PL_ACC 0.046875
#define PL_DEC 0.5
#define PL_FRC 0.046875
#define PL_TOP 6
#define PL_JMP 6.5
#define PL_GRAV 0.21875
#define PL_AIR 0.09375

#define PL_SLP 0.125
#define PL_SLP_ROLL_UP 0.078125
#define PL_SLP_ROLL_DOWN 0.3125

#define PL_FRC_ROLL 0.0234375
#define PL_DEC_ROLL 0.125

#define PL_FOOT_LEVEL 20

using namespace gmath;

struct PlayerAnimations {
    art::Animation &idle;
    art::Animation &boredStart;
    art::Animation &bored;

    art::Animation &walk;
    // art::Animation &walkDiagonal;
    art::Animation &run;
    // art::Animation &runDiagonal;
    art::Animation &dash;
    // art::Animation &dashDiagonal;

    art::Animation &sit;

    art::Animation &roll;
    art::Animation &skidStart;
    art::Animation &skid;
    art::Animation &hurt;
    art::Animation &die;
    art::Animation &push;
    art::Animation &lookUp;

    art::Animation &spring;
    art::Animation &fall;

    art::Animation &n10;
    art::Animation &n100;
    art::Animation &n200;
    art::Animation &n500;
    art::Animation &n1_000;
    art::Animation &n10_000;
};

class Player : public Entity {
public:
    // clang-format off
    Player(
        Position& _pos, 
        art::Artist &artist, 
        PlayerAnimations &anims, 
        std::list<Entity *> &entities, 
        EntityPool &entityPool,
        Camera &cam, 
        terrain::Terrain &_trn, 
        IInputMgr &input, 
        dj::Dj &dj,
        int &rings, 
        int &score, 
        ResourceStore &store,
        Visuals& vis
    )
        : Entity(_pos)
        , anims_(anims)
        , animator_(anims.die)
        , m_entityPool(entityPool)
        , input(input)
        , dj_(dj)
        , rings(rings)
        , score(score)
        , m_collider(dv_pos, spd, gsp, _trn, artist)
        , m_stateMachine(m_props)
        , cam(cam)
        , entities(entities)
        , store_(store)
        , artist_(artist)
        , sndSpring_(store.get<dj::Sound>(store.map<SonicResources>().sounds.spring))
        , sndDestroy_(store.get<dj::Sound>(store.map<SonicResources>().sounds.breaking))
        , sndRing_(store.get<dj::Sound>(store.map<SonicResources>().sounds.ring))
        , sndShield_(store.get<dj::Sound>(store.map<SonicResources>().sounds.player.shield))
        , sndRoll_(store.get<dj::Sound>(store.map<SonicResources>().sounds.player.roll))
        , sndSkid_(store.get<dj::Sound>(store.map<SonicResources>().sounds.player.skid))
        , sndJump_(store.get<dj::Sound>(store.map<SonicResources>().sounds.player.jump))
        , sndRingLoss_(store.get<dj::Sound>(store.map<SonicResources>().sounds.ringLoss))
        , visuals_(vis)
    {};

    // clang-format on

    std::optional<EntityHitBox> chitbox() override { return m_hitbox; }

    void onHitboxCollision(Entity &entity) override;

    void tuduring() { printf("Tuduringl\n"); }
    void init() override;
    void d_update() override;
    void draw(Camera &cam) override;
    bool isEndLv() { return endLv; }
    bool isDied() { return dead; }

    uint8_t d_getType() override { return TYPE_PLAYER; }

private:
    dj::Sound &sndSpring_;
    dj::Sound &sndDestroy_;
    dj::Sound &sndRing_;
    dj::Sound &sndShield_;
    dj::Sound &sndRoll_;
    dj::Sound &sndRingLoss_;
    dj::Sound &sndSkid_;
    dj::Sound &sndJump_;

private:
    art::Artist &artist_;
    PlayerAnimations anims_;
    art::Animator animator_;
    ResourceStore &store_;
    EntityHitBox m_hitbox = EntityHitBox(dv_pos, v2i(8, 16));

    Visuals &visuals_;

    void moveCam(Camera &cam);
    void terrainCollision(Camera &cam);
    void entitiesCollision(std::list<Entity *> &entities, Camera &cam);

    PlayerCollider m_collider;
    PlayerStateMachine m_stateMachine;

    std::list<Entity *> &entities;
    EntityPool &m_entityPool;

    Camera &cam;
    IInputMgr &input;
    dj::Dj &dj_;

    v2f spd = v2f(0.f, 0.f);

    int &rings;
    int &score;

    // enums
    enum FlrMode { FLOOR, RIGHT_WALL, BOTTOM, LEFT_WALL };

    // controlls
    bool canHorMove = true;

    bool debug = false;

    // movement
    float gsp = 0.0;
    float angle = 0;
    float shiftX = 0; ////
    float shiftY = 0; ////
    int enemyCombo = 0;

    Entity *standOn;

    // gameplay
    bool isSpindashDirRight = false;
    bool standOnObj = false;
    bool sTube = false;
    bool endLv = false;
    bool dead = false;

    // timers
    int ringTimer = 0;
    int horizontalLockTimer = 0;
    int camLagTimer = 0;
    int invicTimer = 0;

    // animation
    bool animFlip = false;
    float anim8Angle = 0.0;
    float animAngle = 0.0;
    bool diaAnim = false;

    int layer = 0;

    // debug
    irect lSenRect, rSenRect;
    bool isDebugPressed = false;

    PlayerStateProps m_props{dv_pos, spd,        gsp,           input,
                             dj_,    m_collider, m_stateMachine};

    // === functions === //
    void gameplay();
    void movement();
    void animation();
    void getHit(std::list<Entity *> &entities);

private:
    void collisionSignPost(SignPost &sp, std::list<Entity *> &entities,
                           Camera &cam);

    void collisionSpring(Spring &spring, std::list<Entity *> &entities,
                         Camera &cam);

    void collisionSpikes(Spikes &spikes, std::list<Entity *> &entities,
                         Camera &cam);

    void collisionEnemy(Enemy &enemy, std::list<Entity *> &entities,
                        Camera &cam);

    void collisionMonitor(Monitor &monitor, std::list<Entity *> &entities,
                          Camera &cam);

    void collisionLayerSwitch(LayerSwitcher &ls, std::list<Entity *> &entities,
                              Camera &cam);

    void collisionSTube(GimGHZ_STube &stube, std::list<Entity *> &entities,
                        Camera &cam);

    void collisionBridge(GimGHZ_Bridge &bridge, std::list<Entity *> &entities,
                         Camera &cam);

    void collisionSlope(GimGHZ_SlpPlatform &slope,
                        std::list<Entity *> &entities, Camera &cam);
};