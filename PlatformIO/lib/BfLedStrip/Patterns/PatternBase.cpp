#include "PatternBase.h"

PatternBase::PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0Sk6812Method> *pStrip) :
    _pStrip(pStrip)
{
    _pixelCount = _pStrip->PixelCount();
}
