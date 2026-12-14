#pragma once
#include "sonic/entities/Entity.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

#define SPRING_ANIM_TIMER 15


struct SpringAnimations {
    art::Animation &anim;
    art::Animation &animExpand;
};

class Spring : public Entity 
{
    public:
		enum Rotation {R_UP, R_RIGHT, R_DOWN, R_LEFT};
		Spring(v2f _pos, art::Artist &artist, SpringAnimations anims, bool _red = false, Rotation rotation = R_UP) : 
			Entity(_pos), animator_(anims.anim), anims_(anims), red(_red), rot(rotation), artist_(artist) {};
        void init();
		void d_update();
		void draw(Camera& cam) override;
		void doAnim();
		bool isRed() { return red; }
		Rotation getRotation() { return rot; }
		EntityTypeID type() override { return EntityTypeID::SPRING; }

		uint8_t d_getType() override { return TYPE_SPRING; }
	private:
		art::Artist &artist_;
		art::Animator animator_;
		SpringAnimations anims_;
		int animTimer = SPRING_ANIM_TIMER;
		bool red = false;
		Rotation rot;
        
};