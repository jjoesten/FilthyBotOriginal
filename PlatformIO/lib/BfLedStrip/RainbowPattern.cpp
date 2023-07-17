#include "RainbowPattern.h"
#include "ArduinoLog.h"

RainbowPattern::RainbowPattern()
{

}

void RainbowPattern::setup(NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* pStrip)
{
    _pStrip = pStrip;
    _pixelCount = _pStrip->PixelCount();

    // drawRainbow();

    animations.StartAnimation(0, 100, std::bind(&RainbowPattern::rainbowAnimUpdate, this, std::placeholders::_1));
}

void RainbowPattern::update()
{
    animations.UpdateAnimations();
}

void RainbowPattern::rainbowAnimUpdate(const AnimationParam &param)
{
    // if (param.state == AnimationState_Completed)
    // {
    //     animations.RestartAnimation(param.index);
        
    //     _pStrip->RotateRight(1);
    // }

    if (param.state == AnimationState_Completed)
    {
        animations.RestartAnimation(param.index);

        _frontPixel = (_frontPixel + 1) % _pixelCount; // Increment and wrap
        
        for (int i = 0; i < _pixelCount; i++)
        {
            // Get color from wheel
            byte* c = wheel((i * 256 / _pixelCount) & 255);
            RgbwColor pixelColor = RgbwColor(c[0], c[1], c[2], 0);
            uint16_t pixelIndex = (_frontPixel + i) % _pixelCount;
            // Set pixel on strip
            _pStrip->SetPixelColor(pixelIndex, pixelColor);
        }
    }
}

byte *RainbowPattern::wheel(byte wheelPos)
{
    static byte c[3];

    if (wheelPos < 85)
    {
        c[0]=wheelPos*3;
        c[1]=255 - wheelPos * 3;
        c[2] = 0;
    }
    else if (wheelPos < 170) 
    {
        wheelPos -= 85;
        c[0] = 255 - wheelPos * 3;
        c[1] = 0;
        c[2] = wheelPos * 3;
    }
    else
    {
        wheelPos -= 170;
        c[0] = 0;
        c[1] = wheelPos * 3;
        c[2] = 255 - wheelPos * 3;
    }

    return c;
}

// void RainbowPattern::drawRainbow()
// {
//     byte *c;
//     uint16_t pixelCount = _pStrip -> PixelCount();
//     for (int i = 0; i < pixelCount; i++)
//     {
//         c = wheel((i * 256 / pixelCount) & 255);
//         RgbwColor pixelColor = RgbwColor(c[0], c[1], c[2], 0);

//         _pStrip->SetPixelColor(i, pixelColor);
//     }
// }
