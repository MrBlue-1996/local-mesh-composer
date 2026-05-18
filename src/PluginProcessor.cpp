#include "PluginProcessor.h"
#include "PluginEditor.h"

LocalMeshComposerProcessor::LocalMeshComposerProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

LocalMeshComposerProcessor::~LocalMeshComposerProcessor()
{
}

void LocalMeshComposerProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    midiGenerator.setSampleRate(sampleRate);
}

void LocalMeshComposerProcessor::releaseResources()
{
}

void LocalMeshComposerProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    
    // Pass through audio unchanged (we're a MIDI effect)
    // Analyze incoming MIDI for pattern learning
    if (!midiMessages.isEmpty())
    {
        patternAnalyzer.processIncomingMIDI(midiMessages, getTotalNumInputChannels());
    }
    
    // If we've generated a pattern, inject it into the output
    if (hasGeneratedPattern)
    {
        // Free tier limitation: only output first 4 bars
        if (!licenseManager.isFullVersion() && generatedBars > 4)
        {
            generatedMIDI.clear();
            hasGeneratedPattern = false;
        }
        else
        {
            midiMessages.addEvents(generatedMIDI, 0, buffer.getNumSamples(), 0);
        }
    }
}

void LocalMeshComposerProcessor::analyzeHostPattern()
{
    patternAnalyzer.analyze();
}

void LocalMeshComposerProcessor::generateComplementaryMIDI()
{
    auto analysis = patternAnalyzer.getAnalysis();
    generatedMIDI = midiGenerator.generate(analysis);
    hasGeneratedPattern = true;
    
    // Count bars in generated MIDI
    generatedBars = midiGenerator.countBars(generatedMIDI);
}

void LocalMeshComposerProcessor::activateLicense(const juce::String& key)
{
    licenseManager.activateLicense(key);
}

juce::String LocalMeshComposerProcessor::getLicenseStatus() const
{
    return licenseManager.getStatus();
}

juce::AudioProcessorEditor* LocalMeshComposerProcessor::createEditor()
{
    return new LocalMeshComposerEditor(*this);
}

void LocalMeshComposerProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    stream.writeString(licenseManager.getLicenseKey());
    stream.writeInt(generatedBars);
}

void LocalMeshComposerProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    auto savedKey = stream.readString();
    if (!savedKey.isEmpty())
        licenseManager.activateLicense(savedKey);
    generatedBars = stream.readInt();
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LocalMeshComposerProcessor();
}
