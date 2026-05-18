#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class LocalMeshComposerEditor : public juce::AudioProcessorEditor,
                                 private juce::Timer
{
public:
    LocalMeshComposerEditor(LocalMeshComposerProcessor&);
    ~LocalMeshComposerEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    
    LocalMeshComposerProcessor& audioProcessor;
    
    juce::TextButton analyzeButton{"Analyze Pattern"};
    juce::TextButton generateButton{"Generate MIDI"};
    juce::TextButton exportButton{"Export MIDI"};
    juce::TextButton unlockButton{"Unlock Full Version ($39)"};
    
    juce::TextEditor licenseKeyEditor;
    juce::Label statusLabel;
    juce::Label infoLabel;
    
    juce::Colour primaryColor{0xff6366f1};
    juce::Colour backgroundColor{0xff1e1e1e};
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LocalMeshComposerEditor)
};
