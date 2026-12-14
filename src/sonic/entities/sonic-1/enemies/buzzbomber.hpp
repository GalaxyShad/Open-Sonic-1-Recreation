#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_

#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "sonic/Camera.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/general/Enemy.h"

#define BUZZ_SPD 4

struct EnBuzzAnimations {
    art::Animation &animBody;
    art::Animation &animWings;
    art::Animation &animTurbo;
    art::Animation &animFire;
};

class EnBuzz : public Enemy {
public:
    EnBuzz(v2f _pos, art::Artist &artist, EnBuzzAnimations &anims, art::Animation &animExplosion, art::Animation &animBullet)
        : Enemy(_pos), artist_(artist), animator_(anims.animBody), animatorWings_(anims.animWings), animatorTurbo_(anims.animTurbo), animatorFire_(anims.animFire), animationBullet_(animBullet) {}
    void init();
    void d_update();
    void draw(Camera &cam) override;
    void d_reactingToOthers(std::list<Entity *> &entities);
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
    uint8_t d_getType() override { return TYPE_ENEMY; }
private:
    art::Artist &artist_;
    art::Animator animator_;
    art::Animator animatorWings_;
    art::Animator animatorTurbo_;
    art::Animator animatorFire_;
    art::Animation &animationBullet_;

    float xsp = BUZZ_SPD;
    int moveTimer = 0;
    int idleTimer = 8;
    int fireTimer = 0;
    bool faceRight = false;
    bool fired = false;
};


#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_