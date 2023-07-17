#pragma once

#include "NeoPixelBusLg.h"

class PatternBase
{
public:
    PatternBase();
    virtual void setup(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip);
    virtual void update();

protected:
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* _pStrip;
};