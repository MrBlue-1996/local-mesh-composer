#include "PatternAnalyzer.h"

const std::vector<float> PatternAnalyzer::majorProfile = {
    6.35f, 2.23f, 3.48f, 2.33f, 4.38f, 4.09f, 2.52f, 5.19f, 2.39f, 3.66f, 2.29f, 2.88f
};

const std::vector<float> PatternAnalyzer::minorProfile = {
    6.33f, 2.68f, 3.52f, 5.38f, 2.60f, 3.53f, 2.54f, 4.75f, 3.98f, 2.69f, 3.34f, 3.17f
};

PatternAnalyzer::PatternAnalyzer()
{
}

void PatternAnalyzer::processIncomingMIDI(const juce::MidiBuffer& buffer, int numSamples)
{
    for (const auto metadata : buffer)
    {
        auto message = metadata.getMessage();
        if (message.isNoteOn())
        {
            recordedNotes.push_back(message);
            
            int note = message.getNoteNumber();
            analysis.noteHistogram[note % 12]++; // Chromatic histogram
        }
    }
}

void PatternAnalyzer::analyze()
{
    if (recordedNotes.empty())
        return;
    
    detectKey();
    extractScale();
    analyzeIntervals();
    
    // Calculate note density
    if (!recordedNotes.empty())
    {
        int totalNotes = static_cast<int>(recordedNotes.size());
        // Assume 4 bars of 4/4 time for density calculation
        analysis.noteDensity = totalNotes / 16.0f;
    }
}

void PatternAnalyzer::detectKey()
{
    if (analysis.noteHistogram.empty())
        return;
    
    float bestMajorScore = -1.0f;
    float bestMinorScore = -1.0f;
    int bestMajorKey = 0;
    int bestMinorKey = 0;
    
    // Try all 12 keys
    for (int key = 0; key < 12; ++key)
    {
        float majorScore = 0.0f;
        float minorScore = 0.0f;
        
        for (int note = 0; note < 12; ++note)
        {
            int rotatedNote = (note - key + 12) % 12;
            int count = analysis.noteHistogram[note];
            
            majorScore += count * majorProfile[rotatedNote];
            minorScore += count * minorProfile[rotatedNote];
        }
        
        if (majorScore > bestMajorScore)
        {
            bestMajorScore = majorScore;
            bestMajorKey = key;
        }
        
        if (minorScore > bestMinorScore)
        {
            bestMinorScore = minorScore;
            bestMinorKey = key;
        }
    }
    
    if (bestMajorScore > bestMinorScore)
    {
        analysis.detectedKey = bestMajorKey;
        analysis.isMajor = true;
    }
    else
    {
        analysis.detectedKey = bestMinorKey;
        analysis.isMajor = false;
    }
    
    analysis.rootNote = 60 + analysis.detectedKey; // Middle C octave
}

void PatternAnalyzer::extractScale()
{
    // Major scale intervals: W-W-H-W-W-W-H
    // Minor scale intervals: W-H-W-W-H-W-W
    static const std::vector<int> majorIntervals = {0, 2, 4, 5, 7, 9, 11};
    static const std::vector<int> minorIntervals = {0, 2, 3, 5, 7, 8, 10};
    
    const auto& intervals = analysis.isMajor ? majorIntervals : minorIntervals;
    
    analysis.detectedScale.clear();
    for (int interval : intervals)
    {
        analysis.detectedScale.push_back(analysis.rootNote + interval);
    }
}

void PatternAnalyzer::analyzeIntervals()
{
    if (recordedNotes.size() < 2)
        return;
    
    std::map<int, int> intervalCounts;
    
    for (size_t i = 1; i < recordedNotes.size(); ++i)
    {
        int interval = std::abs(recordedNotes[i].getNoteNumber() - 
                               recordedNotes[i-1].getNoteNumber());
        intervalCounts[interval]++;
    }
    
    // Store top 3 most common intervals
    std::vector<std::pair<int, int>> sortedIntervals(intervalCounts.begin(), intervalCounts.end());
    std::sort(sortedIntervals.begin(), sortedIntervals.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    
    analysis.commonIntervals.clear();
    for (size_t i = 0; i < std::min(size_t(3), sortedIntervals.size()); ++i)
    {
        analysis.commonIntervals.push_back(sortedIntervals[i].first);
    }
}

void PatternAnalyzer::reset()
{
    recordedNotes.clear();
    analysis = PatternAnalysis();
}
