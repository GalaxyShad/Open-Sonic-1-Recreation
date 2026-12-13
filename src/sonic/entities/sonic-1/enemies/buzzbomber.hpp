#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_

#include "engine/core/game_enviroment/artist/Artist.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"
#include "sonic/Camera.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/general/Enemy.h"

#define BUZZ_SPD 4

struct EnBuzzAnimations {
    artist_api::Animation &animBody;
    artist_api::Animation &animWings;
    artist_api::Animation &animTurbo;
    artist_api::Animation &animFire;
};

class EnBuzz : public Enemy {
public:
    EnBuzz(v2f _pos, artist_api::Artist &artist, EnBuzzAnimations &anims, artist_api::Animation &animExplosion, artist_api::Animation &animBullet)
        : Enemy(_pos), artist_(artist), animator_(anims.animBody), animatorWings_(anims.animWings), animatorTurbo_(anims.animTurbo), animatorFire_(anims.animFire), animationBullet_(animBullet) {}
    void init();
    void d_update();
    void draw(Camera &cam) override {
        // auto &spr = animator_.getCurrentFrame();
        // cam.getScr().artist().drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
        //                                        .y = dv_pos.y - cam.getPos().y});
    }
    void d_draw(Camera &cam);
    void d_reactingToOthers(std::list<Entity *> &entities);
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

private:
    artist_api::Artist &artist_;
    artist_api::Animator animator_;
    artist_api::Animator animatorWings_;
    artist_api::Animator animatorTurbo_;
    artist_api::Animator animatorFire_;
    artist_api::Animation &animationBullet_;

    float xsp = BUZZ_SPD;
    int moveTimer = 0;
    int idleTimer = 8;
    int fireTimer = 0;
    bool faceRight = false;
    bool fired = false;
};


#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_BUZZBOMBER_HPP_