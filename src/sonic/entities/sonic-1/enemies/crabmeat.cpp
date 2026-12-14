#include "crabmeat.hpp"
#include "sonic/entities/sonic-1/enemies/bullet.hpp"

void EnCrab::init() {
    dv_hitBoxSize = v2f(42, 30);
    animator_.setSpeed(0.2f);
}

void EnCrab::d_update() {
    if (moveTimer == 0) {
        animator_.setSpeed(0.1f);
        if (faceRight)
            xsp = CRAB_SPD;
        else
            xsp = -CRAB_SPD;
    } else {
        moveTimer--;
        xsp = 0.0;
        if (moveTimer >= 25) {
            animator_.setSpeed(0.0f);
            bulFlag = false;
        } else {
            animator_.setSpeed(0.0f);
            if (!bulFlag) {
                auto [posL, visL] = m_pool.getWorld().archPosVis_.next(v2f(dv_pos.x - 18, dv_pos.y - 8), {.sprite = animationBullet_.frames[0]});
                m_pool.legacy_rawPool().push_back(
                    new Bullet(posL, visL, artist_, animationBullet_, 1, -1));
                auto [posR, visR] = m_pool.getWorld().archPosVis_.next(v2f(dv_pos.x + 18, dv_pos.y - 8), {.sprite = animationBullet_.frames[0]});
                m_pool.legacy_rawPool().push_back(
                    new Bullet(posR, visR, artist_, animationBullet_, 1, 1));
                bulFlag = true;
            }
        }
    }

    if (dv_pos.x > dv_startPos.x + 72) {
        moveTimer = 50;
        faceRight = false;
        xsp *= -1;
    }
    if (dv_pos.x < dv_startPos.x - 72) {
        moveTimer = 50;
        faceRight = true;
        xsp *= -1;
    }

    dv_pos.x += xsp;
    animator_.tick();

    m_tick++;

    trnCollision();

    vis_.sprite = animator_.getCurrentFrame();
}

void EnCrab::trnCollision() {
    m_sensor.setPosition(v2f(
        dv_pos.x + 8 * (m_tick % 2 == 0) * gmath::fsign(xsp), dv_pos.y + 16));

    auto distToGround = m_sensor.getDistance();
    bool colliding = (distToGround >= -8) && (distToGround <= 12);

    if (colliding) {
        dv_pos.y += distToGround;
    } else {
        moveTimer = 50;
        faceRight = !faceRight;
        xsp = -xsp;
    }
}