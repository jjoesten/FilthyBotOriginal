#include "LedStrip.h"
#include <Arduino.h>
#include "ConfigNVS.h"
#include <NeoPixelBusLg.h>

static const char* MODULE_PREFIX = "LedStrip: ";

LedStrip::LedStrip(ConfigBase &ledNvValues) :
    _ledNvValues(ledNvValues)
{
    _isSetup = false;
    _isSleeping = false;
    _ledPin = -1;
    _pixelCount = 0;
}

void LedStrip::setup(ConfigBase* pConfig, const char* ledStripName)
{
    _name = ledStripName;

    // Save config and register callback on config changed
    if (_pHwConfig == NULL)
    {
        _pHwConfig = pConfig;
        _pHwConfig->registerChangeCallback(std::bind(&LedStrip::configChanged, this));
    }

    // Get led config
    ConfigBase ledConfig(pConfig->getString(ledStripName, "").c_str());
    Log.trace("%ssetup name %s configStr %s\n", MODULE_PREFIX, _name.c_str(), ledConfig.getConfigCStrPtr());

    // Get led pin
    String pinStr = ledConfig.getString("ledPin", "");
    if (pinStr.length() != 0)
        _ledPin = ConfigPinMap::getPinFromName(pinStr.c_str());

    // Get pixel count
    _pixelCount = ledConfig.getLong("pixelCount", -1);

    Log.notice("%sLED pin %d, pixel count %d\n", MODULE_PREFIX, _ledPin, _pixelCount);

    if (_ledPin == -1 || _pixelCount == -1)
    {
        Log.warning("%ssetup Invalid ledPin or pixelCount\n", MODULE_PREFIX);
        return;
    }

    // Delete existing NeoStrip if it exists
    if (_pStrip)
        delete _pStrip;

    // Create new NeoStrip
    _pStrip = new NeoPixelBusLg<NeoGrbwFeature, NeoEsp32I2s0X8Sk6812Method>((uint16_t)_pixelCount, (uint8_t)_ledPin);

    // Get strip display properties
    String ledDisplayConfigStr = _ledNvValues.getConfigString();
    if (ledDisplayConfigStr.length() == 0 || ledDisplayConfigStr.equals("{}"))
    {
        Log.trace("%sNo LED display data found in NV storage, defaulting\n", MODULE_PREFIX);
        _ledOn = true;
        _stripBrightness = 255;
        _pattern = "WarmWhite";
    }
    else
    {
        _ledOn = _ledNvValues.getLong("ledOn", 0) == 1;
        _stripBrightness = _ledNvValues.getLong("stripBrightness", 255);
        _pattern = _ledNvValues.getString("pattern", "WarmWhite");
        Log.trace("%sLED Configured: On: %d, Brightness: %d, Pattern: %s\n", MODULE_PREFIX, _ledOn, _stripBrightness, _pattern);
    }

    _pStrip->Begin();
    _pStrip->Show();

    setupPattern();

    _isSetup = true;

}

void LedStrip::setupPattern()
{
    if (_activePattern)
        delete _activePattern;
    
    if (_pattern == "Rainbow")
        _activePattern = new RainbowPattern(_pStrip);
    else if (_pattern == "WarmWhite")
        _activePattern = new SingleColorPattern(_pStrip);
    else if (_pattern == "SingleColor")
        _activePattern = new SingleColorPattern(_pStrip);
    else if (_pattern == "Fire")
        _activePattern = new FirePattern(_pStrip);
    else if (_pattern == "MeteorRain")
        _activePattern = new MeteorRainPattern(_pStrip);

    if (!_activePattern)
        _activePattern = new SingleColorPattern(_pStrip);

    _activePattern->setup();
}

void LedStrip::service()
{
    _pStrip->SetLuminance(_stripBrightness);

    _activePattern->update();

    _pStrip->Show();
}

void LedStrip::updateLedFromConfig(const char* pLedJson)
{
    bool changed = false;

    bool ledOn = RdJson::getLong("ledOn", 0, pLedJson) == 1;
    if (!ledOn == _ledOn)
    {
        _ledOn = ledOn;
        changed = true;
    }

    uint8_t stripBrightness = RdJson::getLong("stripBrightness", 0, pLedJson);
    if (stripBrightness != _stripBrightness)
    {
        _stripBrightness = stripBrightness;
        changed = true;
    }

    String patternParams = RdJson::getString("patternParams", "", pLedJson);
    if (patternParams != _patternParams)
    {
        _patternParams = patternParams;
        changed = true;
    }

    String pattern = RdJson::getString("pattern", "", pLedJson);
    if (pattern != _pattern)
    {
        _pattern = pattern;
        changed = true;
        setupPattern();
    }    

    if (changed)
        updateNv();
}

const char* LedStrip::getConfigStrPtr()
{
    return _ledNvValues.getConfigCStrPtr();
}

void LedStrip::configChanged()
{
    Log.trace("%sconfigChanged\n", MODULE_PREFIX);
    setup(_pHwConfig, _name.c_str());
}

void LedStrip::updateNv()
{
    String jsonStr;
    jsonStr += "{";
    jsonStr += "\"ledOn\":";
    jsonStr += _ledOn ? "1" : "0";
    jsonStr += ",";
    jsonStr += "\"stripBrightness\":";
    jsonStr += _stripBrightness;
    jsonStr += ",";
    jsonStr += "\"pattern\":\"" + _pattern + "\"";
    jsonStr += ",";
    jsonStr += "\"patternParams\":\"" + _patternParams + "\"";
    jsonStr += "}";
    _ledNvValues.setConfigData(jsonStr.c_str());
    _ledNvValues.writeConfig();
    Log.trace("%supdateNv() : wrote %s\n", MODULE_PREFIX, _ledNvValues.getConfigCStrPtr());
}



void LedStrip::setSleepMode(bool sleep)
{
    _isSleeping = sleep;
}