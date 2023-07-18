#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>


class RainbowPattern: public PatternBase
{
public:
    RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);

    void setup();
    void update();

private:
    NeoPixelAnimator animations{1};
    void rainbowAnimUpdate(const AnimationParam& param);
    byte* wheel(byte wheelPos);

    uint16_t _pixelCount = 0;
    uint16_t _frontPixel = 0;
};