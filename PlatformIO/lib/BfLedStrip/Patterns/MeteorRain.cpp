#include "MeteorRain.h"

MeteorRainPattern::MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
}

void MeteorRainPattern::setup()
{
    _pStrip->ClearTo(RgbwColor(0,0,0,0));
    animations.StartAnimation(0, 5000, std::bind(&MeteorRainPattern::meteorAnimUpdate, this, std::placeholders::_1));
    animations.StartAnimation(1, 50, std::bind(&MeteorRainPattern::fadeAnimUpdate, this, std::placeholders::_1));
}

void MeteorRainPattern::update()
{
    animations.UpdateAnimations();
}

void MeteorRainPattern::fadeAnimUpdate(const AnimationParam &param)
{
    if (param.state == AnimationState_Completed)
    {
        // Fade
        for (int i = 0; i < _pixelCount; i++)
        {
            if ((!_randomDecay) || (random(10) > 5))
            {
                RgbwColor color = _pStrip->GetPixelColor(i);
                color.Darken(_meteorTrailDecay);
                _pStrip->SetPixelColor(i, color);
            }
        }

        animations.RestartAnimation(param.index);
    }
}

void MeteorRainPattern::meteorAnimUpdate(const AnimationParam &param)
{
    // Meteor
    float progress = meteorEase(param.progress);
    uint8_t nextPixel = progress * _pixelCount;

    _pStrip->SetPixelColor(nextPixel, _meteorColor);

    if (param.state == AnimationState_Completed)
        animations.RestartAnimation(param.index);
}
