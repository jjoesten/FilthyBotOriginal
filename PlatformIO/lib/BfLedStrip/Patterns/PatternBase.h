#pragma once

#include "NeoPixelBusLg.h"

class PatternBase
{
public:
    PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);
    virtual void setup() = 0;
    virtual void update() = 0;

protected:
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* _pStrip;

    uint16_t _pixelCount = 0;
};