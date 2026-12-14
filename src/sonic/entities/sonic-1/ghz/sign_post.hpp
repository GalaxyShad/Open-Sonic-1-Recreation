#pragma once

#include "sonic/entities/Entity.h"

#include "engine/core/Geometry.h"
#include "engine/core/game_enviroment/artist/Animator.h"
#include "engine/core/game_enviroment/artist/ArtistStructs.h"

struct SignPostAnimations {
    artist_api::Animation &animEggman;
    artist_api::Animation &animSpin;
    artist_api::Animation &animSonic;
    artist_api::Animation &animStick;
};

class SignPost : public Entity
{
   public:
        SignPost(v2f _pos, artist_api::Artist &artist, SignPostAnimations &anims) : Entity(_pos), animator_(anims.animEggman), anims_(anims), animatorStick_(anims.animStick), artist_(artist) {}
        void init() {
            animCount = 0;
            dv_hitBoxSize = v2f(48, 48);
            animator_.setSpeed(0.0f);
        }
        void draw(Camera& cam) {
            auto &spr = animator_.getCurrentFrame();
            artist_.drawSprite(spr, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y - cam.getPos().y});
            auto &sprStick_ = animatorStick_.getCurrentFrame();
            artist_.drawSprite(sprStick_, {.x = dv_pos.x - cam.getPos().x,
                                                   .y = dv_pos.y + 24 - cam.getPos().y}); 
        }
        void d_update() {
            if(spin_){
                if(animCount==0){
                    animator_.changeTo(anims_.animSpin);
                    animator_.setSpeed(0.5f);
                }
                if (animCount < 108) {
                    animCount++;
                }
                else {
                    animator_.changeTo(anims_.animSonic);
                    animator_.setSpeed(0.0f);
                }
            }
            animator_.tick();
        }
        EntityTypeID type() override { return EntityTypeID::DEPRECATED; }

        void setAnim(bool spin) { spin_=spin; }

        uint8_t d_getType() override { return TYPE_SIGN_POST; }
    private:
        artist_api::Artist &artist_;
        artist_api::Animator animator_;
        artist_api::Animator animatorStick_;
        SignPostAnimations anims_;
        int spin_ = false;
        int animCount = 0;
};
