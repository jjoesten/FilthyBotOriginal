#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>
#include <vector>

class FirePattern: public PatternBase
{
public:
    FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);

    void setup();
    void update();

private:
    NeoPixelAnimator animations{1};
    void fireAnimUpdate(const AnimationParam& param);
    void setPixelHeatColor(int pixel, byte heat);

    uint8_t _sparking = 25;
    uint8_t _cooling = 5;
    std::vector<uint8_t> _heat;
};