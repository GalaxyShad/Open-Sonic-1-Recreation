#include "bullet.hpp"

void Bullet::init() {
    dv_hitBoxSize = v2f(14, 14);
    if (mode == 0) {
        xsp = 2 * dir;
        ysp = 2;
    } else {
        ysp = -4;
        xsp = 1 * dir;
    }
    animator_.setSpeed(0.2f);
}

void Bullet::d_update() {
    animator_.setSpeed(0.2f);

    dv_pos.x += xsp;
    dv_pos.y += ysp;

    if (mode != 0)
        ysp += grv;

    animator_.tick();
    
    bool flip = false;
    if (dir == 1)
        flip = true;

    vis_.sprite = animator_.getCurrentFrame();
    vis_.flip.x = flip;
}