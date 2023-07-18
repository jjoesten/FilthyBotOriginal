#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>
#include <vector>


class SingleColorPattern: public PatternBase
{
public:
    SingleColorPattern();

    void setup(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);
    void update();

private:

    uint16_t _pixelCount = 0;
};