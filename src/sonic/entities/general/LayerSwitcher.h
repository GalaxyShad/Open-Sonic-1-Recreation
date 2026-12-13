#pragma once

#include "sonic/entities/Entity.h"

class LayerSwitcher : public Entity 
{
    public:
        LayerSwitcher(v2f _pos, v2f _hBox, uint8_t _mode) : 
            Entity(_pos) { mode = _mode; dv_hitBoxSize = _hBox;}
        void d_update() {}
        uint8_t getMode() { return mode; };

        EntityTypeID type() override { return EntityTypeID::LAYER_SWITCH; }

        uint8_t d_getType() override { return TYPE_LAYER_SWITCH; }
    private:
        uint8_t mode;
};