#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_

#include "engine/core/game_enviroment/artist/Artist.h"
#include "sonic/entities/Entity.h"
#include "sonic/entities/general/Enemy.h"

class EnChopper : public Enemy {
public:
    EnChopper(v2f _pos, artist_api::Artist &artist, artist_api::Animation &anim, artist_api::Animation &animExplosion)
        : Enemy(_pos), artist_(artist), animExplosion_(animExplosion), animator_(anim) {}
    void init();
    void d_update();
    void draw(Camera &cam) override {
        auto &spr = animator_.getCurrentFrame();
        artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                               .y = dv_pos.y - cam.getPos().y});
    }

    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

    uint8_t d_getType() override { return TYPE_ENEMY; }
private:
    artist_api::Artist &artist_;
    artist_api::Animation &animExplosion_;
    artist_api::Animator animator_;
    float ysp = 0;
};


#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_CHOPPER_HPP_