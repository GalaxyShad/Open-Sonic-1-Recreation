#include "Spring.h"

void Spring::init()
{
	if (rot == R_UP || rot == R_DOWN)
		dv_hitBoxSize = v2f(28, 16);
	else {
		dv_platform = true;
		dv_hitBoxSize = v2f(16, 28);
	}
	animator_.setSpeed(0);
}

void Spring::doAnim()
{
	animTimer = SPRING_ANIM_TIMER;
}

void Spring::d_update()
{
	if (animTimer==0) animator_.changeTo(anims_.anim);
	if (animTimer==15) animator_.changeTo(anims_.animExpand);
	animTimer--;
	
	float angle = 0;
	switch (rot) {
		case R_UP: angle = 0; ;break;
		case R_RIGHT: angle = 90; break;
		case R_DOWN: angle = 180; break;
		case R_LEFT: angle = 270; break;
	}
	
	vis_.sprite = animator_.getCurrentFrame();
	vis_.rotation.fromDegrees(angle);
}

