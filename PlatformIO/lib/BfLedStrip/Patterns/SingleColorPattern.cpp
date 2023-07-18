#include "SingleColorPattern.h"
#include "ArduinoLog.h"

SingleColorPattern::SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip) :
    PatternBase(pStrip)
{
    _pStrip = pStrip;
}

SingleColorPattern::SingleColorPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method> *pStrip, RgbwColor initialColor) :
    PatternBase(pStrip)
{
    _pStrip = pStrip;
    _pixelColor = initialColor;
}

void SingleColorPattern::setup()
{
    _pixelCount = _pStrip->PixelCount();
}

void SingleColorPattern::update()
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, RgbwColor(0,0,0,255));
}
