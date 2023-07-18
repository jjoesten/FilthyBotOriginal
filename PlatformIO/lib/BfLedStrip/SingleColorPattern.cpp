#include "SingleColorPattern.h"
#include "ArduinoLog.h"

SingleColorPattern::SingleColorPattern()
{

}

void SingleColorPattern::setup(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip)
{
    _pStrip = pStrip;
    _pixelCount = _pStrip->PixelCount();
}

void SingleColorPattern::update()
{
    for (int i = 0; i < _pixelCount; i++)
        _pStrip->SetPixelColor(i, RgbwColor(0,0,0,255));
}
