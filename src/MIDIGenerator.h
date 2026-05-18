#pragma once

#include <JuceHeader.h>
#include "PatternAnalyzer.h"
#include <random>

class MIDIGenerator
{
public:
    MIDIGenerator();
    
    void setSampleRate(double rate) { sampleRate = rate; }
    juce::MidiBuffer generate(const PatternAnalysis& analysis);
    int countBars(const juce::MidiBuffer& buffer) const;

private:
    void generateMelody(juce::MidiBuffer& buffer, const PatternAnalysis& analysis);
    void generateHarmony(juce::MidiBuffer& buffer, const PatternAnalysis& analysis);
    int selectNoteFromScale(const std::vector<int>& scale, int previousNote);
    int secondsToSamples(double seconds) const;
    
    double sampleRate{44100.0};
    std::mt19937 rng;
    std::uniform_real_distribution<float> randomFloat{0.0f, 1.0f};
};
