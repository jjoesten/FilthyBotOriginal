#pragma once

#include "Utils.h"
#include "ConfigNVS.h"
#include "ConfigPinMap.h"
#include <NeoPixelBusLg.h>

#include "Patterns/RainbowPattern.h"
#include "Patterns/SingleColorPattern.h"
#include "Patterns/FirePattern.h"
#include "Patterns/MeteorRain.h"

class PatternBase;

class LedStrip
{
public:
    LedStrip(ConfigBase &ledNvValues);
    void setup(ConfigBase *pConfig, const char* ledStripName);
    void service();
    const char* getConfigStrPtr();
    void updateLedFromConfig(const char* ledStripName);
    void setSleepMode(bool sleep);

private:
    void configChanged();
    void updateNv();

    void setupPattern();

private:
    String _name;
    ConfigBase* _pHwConfig;
    uint8_t _ledPin;
    bool _isSetup;
    bool _isSleeping;

    // Values that can be set by UI via JSON string
    bool _ledOn;
    uint8_t _stripBrightness;
    String _pattern;
    String _patternParams;

    ConfigBase& _ledNvValues;

    // NeoPixelBus objects
    uint16_t _pixelCount;
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* _pStrip = NULL;

    // LED Pattern
    PatternBase* _activePattern;
};