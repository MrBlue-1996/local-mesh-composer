#pragma once

#include <JuceHeader.h>

class LicenseManager
{
public:
    LicenseManager();
    
    bool isFullVersion() const { return fullVersion; }
    void activateLicense(const juce::String& key);
    juce::String getStatus() const;
    juce::String getLicenseKey() const { return savedKey; }

private:
    bool validateKey(const juce::String& key);
    juce::String hashKey(const juce::String& key);
    
    bool fullVersion{false};
    juce::String savedKey;
};
