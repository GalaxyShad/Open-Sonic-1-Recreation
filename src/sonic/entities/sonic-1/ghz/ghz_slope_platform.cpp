#include "ghz_slope_platform.hpp"

void GimGHZ_SlpPlatform::init() 
{
    deathTimer = -1;
    dv_hitBoxSize = v2f(96.0, 84.0);
    dv_platPushUp = false;
}

void GimGHZ_SlpPlatform::d_update() { 
    if (deathTimer != -1) {
        if (deathTimer != 0) {
            deathTimer--;
        } else {
            dv_living = false;
            v2f _p = d_getPos();

            if (!isLeft) {
                // _p.x -= 48; _p.y -= 56;
                for (int i = 0; i < 36; i++){
                    v2f offset = v2f((i%6)*16, (i/6)*16);
                    art::Sprite part_spr = spr_;
                    part_spr.rect = {48+offset.x,  offset.y,  16, 16};
                    m_pool.legacy_rawPool().push_front(new GimGHZ_SlpPlatformPart(m_pool.nextPos(v2f(_p.x+offset.x, _p.y+offset.y)), artist_, part_spr, i, false));
                }

            } else {
                // _p.x += 32; _p.y -= 56;
                for (int i = 0; i < 36; i++){
                    v2f offset = v2f((i%6)*16, (i/6)*16);
                    art::Sprite part_spr = spr_;
                    part_spr.rect = {48+offset.x,  offset.y,  16, 16};
                    m_pool.legacy_rawPool().push_front(new GimGHZ_SlpPlatformPart(m_pool.nextPos(v2f(_p.x-offset.x, _p.y+offset.y)), artist_, part_spr, i, true));
                }
            }
        }
    }
}
