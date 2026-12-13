#ifndef SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_
#define SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_

#include "engine/core/game_enviroment/artist/Animator.h"
#include "sonic/entities/Entity.h"

class Bullet : public Entity {
public:
    Bullet(v2f _pos, artist_api::Artist &artist, artist_api::Animation &anim, uint8_t _mode, int _dir = -1) : Entity(_pos), artist_(artist), animator_(anim) {
        mode = _mode;
        dir = _dir;
        init();
    }
    void init();
    void d_update();
    void draw(Camera &cam) override;
    EntityTypeID type() override { return EntityTypeID::DEPRECATED; }
    uint8_t d_getType() override { return TYPE_BULLET; }

private:
    artist_api::Artist &artist_;
    artist_api::Animator animator_;
    
    float ysp = 0;
    float xsp = 0;
    uint8_t mode = 0; // 0 - Buzz 1 - Crab
    int dir = -1;
    const float grv = 0.21875;
};

#endif // SONIC_ENTITIES_SONIC_1_ENEMIES_BULLET_HPP_