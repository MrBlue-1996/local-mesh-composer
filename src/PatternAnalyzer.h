#pragma once

#include <JuceHeader.h>
#include <vector>
#include <map>

struct PatternAnalysis
{
    std::vector<int> detectedScale; // MIDI note numbers in scale
    int rootNote{60}; // Middle C default
    int averageTempo{120};
    float noteDensity{0.5f}; // Notes per beat
    std::map<int, int> noteHistogram; // Note -> occurrence count
    std::vector<int> commonIntervals; // Melodic intervals
    int detectedKey{0}; // 0-11 for C-B
    bool isMajor{true};
};

class PatternAnalyzer
{
public:
    PatternAnalyzer();
    
    void processIncomingMIDI(const juce::MidiBuffer& buffer, int numSamples);
    void analyze();
    PatternAnalysis getAnalysis() const { return analysis; }
    void reset();

private:
    void detectKey();
    void extractScale();
    void analyzeIntervals();
    
    std::vector<juce::MidiMessage> recordedNotes;
    PatternAnalysis analysis;
    
    // Krumhansl-Schmuckler key profiles
    static const std::vector<float> majorProfile;
    static const std::vector<float> minorProfile;
};
