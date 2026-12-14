#include "Ring.h"
#include "engine/core/GameMath.h"

#include "sonic/entities/Player.h"
#include "Ring.h"
#include "engine/entity/entity-pool.hpp"
#include "sonic/entities/components/visuals.hpp"

Ring* Ring::CreateRow(EntityPool& entityPool, terrain::Terrain &_trn, 
	v2f startPosition, art::Artist &artist, RingAnimations &anims, int count,
    float direction, float spaceBetween
){
	float sina = sin(radians(direction));
	float cosa = cos(radians(direction));

    auto ringPos = startPosition;

    auto nextRing = [&]() {
        auto [pos, vis] = entityPool.getWorld().archPosVis_.next({ringPos}, {.sprite = anims.animIdle.frames[0]});

        return new Ring(pos, vis, artist, anims, entityPool, _trn);
    };

    for (int i = 0; i < count - 1; i++) {
        entityPool.create(nextRing());

        ringPos.x += (16 + spaceBetween) * cosa;
        ringPos.y += (16 + spaceBetween) * sina;
	}

    return nextRing();
}

void Ring::init() {
    // m_anim.create(TEX_OBJECTS);
    // m_anim.set(80, 80, 0.0);
    // animator_.setSpeed(0);
    animator_.setSpeed(0.1f);
}

void Ring::d_update() {
    // float frame = 80 + fmod(GameLoopTicker::instance().getTickFloat() / 10, 4);

    // m_anim.set(frame, frame, (m_bouncing) ? ((256 - m_liveTimer) / 64) : 0.0);
    animator_.tick();

    if (!m_bouncing)
        return;

    dv_pos.x += m_spd.x;
    dv_pos.y += m_spd.y;
    
    m_spd.y += 0.09375;

    m_gndSensor.setPosition(v2f(dv_pos.x, dv_pos.y + 16));
    if (m_gndSensor.getDistance() <= 0)
        m_spd.y *= -0.75;

    if (m_liveTimer > 0)
        m_liveTimer--;

    vis_.sprite = animator_.getCurrentFrame();
}

void Ring::onHitboxCollision(Entity &entity) {
    if (entity.d_getType() != TYPE_PLAYER)
        return;

    auto& pl = entity.castTo<Player>();

    pl.tuduring();    
}
