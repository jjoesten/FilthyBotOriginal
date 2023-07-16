#include "PatternBase.h"

PatternBase::PatternBase()
{
}

void PatternBase::setup(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method> *pStrip)
{
    _pStrip = pStrip;
}

void PatternBase::update()
{
}
