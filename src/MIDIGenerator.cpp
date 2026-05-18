#include "MIDIGenerator.h"

MIDIGenerator::MIDIGenerator()
{
    rng.seed(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
}

juce::MidiBuffer MIDIGenerator::generate(const PatternAnalysis& analysis)
{
    juce::MidiBuffer buffer;
    
    if (analysis.detectedScale.empty())
        return buffer;
    
    // Generate complementary parts based on note density
    if (analysis.noteDensity < 0.3f)
    {
        // Sparse input -> generate melody
        generateMelody(buffer, analysis);
    }
    else
    {
        // Dense input -> generate harmony/pads
        generateHarmony(buffer, analysis);
    }
    
    return buffer;
}

void MIDIGenerator::generateMelody(juce::MidiBuffer& buffer, const PatternAnalysis& analysis)
{
    // Generate 16 bars (64 beats in 4/4)
    int beatsPerBar = 4;
    int totalBars = 16;
    double beatDuration = 60.0 / analysis.averageTempo;
    
    int previousNote = analysis.rootNote;
    
    for (int bar = 0; bar < totalBars; ++bar)
    {
        for (int beat = 0; beat < beatsPerBar; ++beat)
        {
            // Probabilistic note generation (70% chance)
            if (randomFloat(rng) < 0.7f)
            {
                int note = selectNoteFromScale(analysis.detectedScale, previousNote);
                int velocity = 80 + static_cast<int>(randomFloat(rng) * 20); // 80-100
                
                double startTime = (bar * beatsPerBar + beat) * beatDuration;
                double duration = beatDuration * (randomFloat(rng) < 0.3f ? 0.5 : 1.0); // Occasional short notes
                
                buffer.addEvent(juce::MidiMessage::noteOn(1, note, juce::uint8(velocity)),
                              secondsToSamples(startTime));
                buffer.addEvent(juce::MidiMessage::noteOff(1, note),
                              secondsToSamples(startTime + duration));
                
                previousNote = note;
            }
        }
    }
}

void MIDIGenerator::generateHarmony(juce::MidiBuffer& buffer, const PatternAnalysis& analysis)
{
    // Generate sustained chords (whole note durations)
    int beatsPerBar = 4;
    int totalBars = 16;
    double beatDuration = 60.0 / analysis.averageTempo;
    double chordDuration = beatDuration * 4; // Whole note
    
    // Common chord progressions in key
    std::vector<std::vector<int>> chordProgression;
    
    if (analysis.isMajor)
    {
        // I - V - vi - IV
        chordProgression = {
            {0, 2, 4},  // I (root, third, fifth)
            {4, 6, 1},  // V
            {5, 0, 2},  // vi
            {3, 5, 0}   // IV
        };
    }
    else
    {
        // i - VII - VI - VII
        chordProgression = {
            {0, 2, 4},  // i
            {6, 1, 3},  // VII
            {5, 0, 2},  // VI
            {6, 1, 3}   // VII
        };
    }
    
    for (int bar = 0; bar < totalBars; ++bar)
    {
        const auto& chord = chordProgression[bar % chordProgression.size()];
        double startTime = bar * beatsPerBar * beatDuration;
        
        for (int scaleIndex : chord)
        {
            int note = analysis.detectedScale[scaleIndex % analysis.detectedScale.size()];
            
            buffer.addEvent(juce::MidiMessage::noteOn(1, note, juce::uint8(60)),
                          secondsToSamples(startTime));
            buffer.addEvent(juce::MidiMessage::noteOff(1, note),
                          secondsToSamples(startTime + chordDuration));
        }
    }
}

int MIDIGenerator::selectNoteFromScale(const std::vector<int>& scale, int previousNote)
{
    if (scale.empty())
        return 60;
    
    // Prefer stepwise motion (conjunct movement)
    std::vector<int> candidates;
    
    for (int note : scale)
    {
        int interval = std::abs(note - previousNote);
        if (interval <= 3) // Within a third
            candidates.push_back(note);
    }
    
    if (candidates.empty())
        candidates = scale;
    
    int index = static_cast<int>(randomFloat(rng) * candidates.size());
    return candidates[index % candidates.size()];
}

int MIDIGenerator::countBars(const juce::MidiBuffer& buffer) const
{
    // Simple heuristic: count note-on events and divide by typical notes per bar
    int noteCount = 0;
    for (const auto metadata : buffer)
    {
        if (metadata.getMessage().isNoteOn())
            ++noteCount;
    }
    
    // Assume ~4 notes per bar on average
    return (noteCount + 3) / 4;
}

int MIDIGenerator::secondsToSamples(double seconds) const
{
    return static_cast<int>(seconds * sampleRate);
}
