#include "ghz_bridge.hpp"
#include <cmath>

void GimGHZ_Bridge::init() 
{
    dv_hitBoxSize = v2f(16.0, 16.0);
    dv_platform = true;
    dv_platPushUp = false;
}

float GimGHZ_Bridge::getY() 
{
     
    float LogDistance = 1.0 / float((count - number) + 1);
    return dv_startPos.y + float(maxDepression * sinf(radians(90.0 * (1.0 - LogDistance))));
}
