#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class MeteorRainPattern: public PatternBase
{
public: 
    MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);

    void setup();
    void update();

private:
    NeoPixelAnimator animations{2};
    void meteorAnimUpdate(const AnimationParam& param);
    void fadeAnimUpdate(const AnimationParam& param);

    AnimEaseFunction meteorEase = NeoEase::ExponentialIn;
    RgbwColor _meteorColor = RgbwColor(255, 0, 255, 0);

    uint8_t _meteorTrailDecay = 20;
    bool _randomDecay = true;

};