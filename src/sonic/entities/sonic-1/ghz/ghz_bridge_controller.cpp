#include "ghz_bridge_controller.hpp"
#include <cmath>

GimGHZ_BridgeController::GimGHZ_BridgeController(Position& _pos, art::Artist &artist, art::Sprite &spr, uint8_t count, EntityPool& pool) : Entity(_pos), spr_(spr), artist_(artist)
{
    segmentsCount = count;
    segments = new GimGHZ_Bridge*[count];
	for(int i = -count / 2; i < count / 2; i++) {
        auto [pos, vis] = pool.getWorld().archPosVis_.next(v2f(_pos.x + i * 16, _pos.y), {.sprite = spr_});
        GimGHZ_Bridge* segment = new GimGHZ_Bridge(pos, vis, artist, spr_);
        
        if (i < 0)
            segment->maxDepression = ((count / 2) + i + 1) * 2;
        else 
            segment->maxDepression = ((count / 2) - i) * 2;

        segment->count = segmentsCount;
        segment->number = count / 2 + i;

        segments[count / 2 + i] = segment;
		pool.legacy_rawPool().push_back(segment);
    }
}

void GimGHZ_BridgeController::init() 
{
    dv_hitBoxSize = v2f(16.0, 16.0);
}

void GimGHZ_BridgeController::d_update() 
{
    float LogDistance = 0;
    bool isActiveExist = false;
    for (int i = 0; i < segmentsCount; i++)
    {
        if ((*segments[i]).isActive()) {
            curSegment = i;
            isActiveExist = true;
            angle = 90;
        }
        (*segments[i]).setActive(false);
    }
    if (!isActiveExist && angle > 0)
        angle -= 5;

    for (int i = 0; i < segmentsCount; i++) {
            
        float log_difference = fabs((i+1) - float(curSegment));
            
        if (i < curSegment) 
            LogDistance = log_difference / float(curSegment); 
        else
            LogDistance = log_difference / float((segmentsCount - curSegment) + 1);
            
        float xx, yy;
        xx = (*segments[i]).d_getStartPos().x;
        yy = (*segments[i]).d_getStartPos().y;

        float logY = yy + ((*segments[curSegment]).maxDepression * sinf(radians(float(angle) * (1.0 - LogDistance))));
        (*segments[i]).d_setPos(v2f(xx, logY));
    }
}
