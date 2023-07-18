#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>
#include <vector>


class SingleColorPattern: public PatternBase
{
public:
    SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);
    SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip, RgbwColor initialColor);

    void setup();
    void update();

private:
    uint16_t _pixelCount = 0;
    RgbwColor _pixelColor = RgbwColor(0,0,0,255);
};