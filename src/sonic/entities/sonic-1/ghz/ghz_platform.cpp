#include "ghz_platform.hpp"
#include <cmath>

void GimGHZ_Platform::init() 
{
    dv_hitBoxSize = v2f(64.0, 26.0);
    dv_platform = true;
    angle = 0;

    xsp = 0;
    ysp = 0;

    falling = false;
    fallTimer = -1;
}

void GimGHZ_Platform::d_update() 
{
    if (isFalling()) {
        if (fallTimer > 0) {
            fallTimer--;
        } else {
            dv_platform = false;
            ysp += 0.09375;
            dv_pos.y += ysp;
        }
    }

    if (!mooving) return;

    switch (dir)
    {
        case 0: xsp = cosf(radians(angle)) * spd; break;
        case 1: xsp = -cosf(radians(angle)) * spd; break;
        case 2: ysp = -cosf(radians(angle)) * spd; break;
        case 3: ysp = cosf(radians(angle)) * spd; break;
    }

    dv_pos.x += xsp;
    dv_pos.y += ysp;

    angle += 1;
    if (angle >= 360)
        angle = 0;
        
    vis_.sprite = spr_;
}
