#pragma once

#include <JuceHeader.h>
#include "PatternAnalyzer.h"
#include "MIDIGenerator.h"
#include "LicenseManager.h"

class LocalMeshComposerProcessor : public juce::AudioProcessor
{
public:
    LocalMeshComposerProcessor();
    ~LocalMeshComposerProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Local Mesh Composer"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Custom interface
    void analyzeHostPattern();
    void generateComplementaryMIDI();
    bool isLicensed() const { return licenseManager.isFullVersion(); }
    void activateLicense(const juce::String& key);
    juce::String getLicenseStatus() const;

private:
    PatternAnalyzer patternAnalyzer;
    MIDIGenerator midiGenerator;
    LicenseManager licenseManager;
    
    juce::MidiBuffer generatedMIDI;
    bool hasGeneratedPattern{false};
    int generatedBars{0};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LocalMeshComposerProcessor)
};
