#pragma once

#include "Utils.h"
#include "ConfigNVS.h"
#include "ConfigPinMap.h"
#include <NeoPixelBusLg.h>

#include "RainbowPattern.h"
#include "SingleColorPattern.h"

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

    ConfigBase& _ledNvValues;

    // NeoPixelBus objects
    uint16_t _pixelCount;
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>* _pStrip = NULL;

    // LED Pattern
    RainbowPattern _rainbowPattern;

};