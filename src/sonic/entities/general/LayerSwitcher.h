#pragma once

#include "sonic/entities/Entity.h"
#include "sonic/entities/components/position.hpp"

class LayerSwitcher : public Entity 
{
    public:
        LayerSwitcher(Position& _pos, v2f _hBox, uint8_t _mode) : 
            Entity(_pos) { mode = _mode; dv_hitBoxSize = _hBox;}
        void d_update() {}
        uint8_t getMode() { return mode; };


        uint8_t d_getType() override { return TYPE_LAYER_SWITCH; }
    private:
        uint8_t mode;
};