#include "FirePattern.h"
#include "ArduinoLog.h"

FirePattern::FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _heat.resize(_pStrip->PixelCount());
}

void FirePattern::setup()
{
    animations.StartAnimation(0, 15, std::bind(&FirePattern::fireAnimUpdate, this, std::placeholders::_1));
}

void FirePattern::update()
{
    animations.UpdateAnimations();
}

void FirePattern::fireAnimUpdate(const AnimationParam &param)
{
    if (param.state == AnimationState_Completed)
    {
        animations.RestartAnimation(param.index);

        // Cool all pixels down
        for (int i = 0; i < _pixelCount; i++)
        {
            uint8_t cooldown = random(0, _cooling);
            if (cooldown > _heat[i])
                _heat[i] = 0;
            else
                _heat[i] = _heat[i] - cooldown;
        }

        // Diffuse heat
        // Center to beginning
        for (int k = _pixelCount / 2; k >= 2; k--)
            _heat[k] = (_heat[k-1] + (_heat[k-2]*2)) / 3;
        // Center to end
        for (int k = _pixelCount / 2; k <= _pixelCount - 3; k++)
            _heat[k] = (_heat[k+1] + (_heat[k+2]*2)) / 3;

        

        // Ignite new sparks at start of strip
        if (random(100) < _sparking)
        {
            uint8_t yb = random(7);
            _heat[yb] = min(255, _heat[yb] + (int)random(160, 255));

            uint8_t ye = random(_pixelCount-8, _pixelCount-1);
            _heat[ye] = min(255, _heat[ye] + (int)random(160, 255));
        }

        

        // Convert heat to pixel color and apply to strip
        for (int i = 0; i < _pixelCount; i++)
            setPixelHeatColor(i, _heat[i]);
    }
}

void FirePattern::setPixelHeatColor(int pixel, byte temp)
{
    byte t192 = round((temp/255.0)*191);    // 0-191
    byte heatramp = t192 & 0x3F;            // 0..63
    heatramp <<= 2;                         // 0..252

    RgbwColor pixelColor;
    if (t192 > 0x80)
        pixelColor = RgbwColor(255, 255, heatramp, 0);
    else if (t192 > 0x40)
        pixelColor = RgbwColor(255, heatramp, 0, 0);
    else
        pixelColor = RgbwColor(heatramp, 0, 0, 0);

    _pStrip->SetPixelColor(pixel, pixelColor);
}
