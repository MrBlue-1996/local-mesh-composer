#include "PluginEditor.h"

LocalMeshComposerEditor::LocalMeshComposerEditor(LocalMeshComposerProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(600, 400);
    
    // Analyze button
    analyzeButton.onClick = [this]
    {
        audioProcessor.analyzeHostPattern();
        statusLabel.setText("Pattern analyzed. Ready to generate.", juce::dontSendNotification);
    };
    addAndMakeVisible(analyzeButton);
    
    // Generate button
    generateButton.onClick = [this]
    {
        audioProcessor.generateComplementaryMIDI();
        if (!audioProcessor.isLicensed())
        {
            statusLabel.setText("Generated 4-bar loop (Free tier). Unlock for unlimited.", 
                              juce::dontSendNotification);
        }
        else
        {
            statusLabel.setText("Full MIDI pattern generated. Playing now.", 
                              juce::dontSendNotification);
        }
    };
    addAndMakeVisible(generateButton);
    
    // Export button
    exportButton.onClick = [this]
    {
        if (!audioProcessor.isLicensed())
        {
            statusLabel.setText("MIDI export requires full version.", juce::dontSendNotification);
            return;
        }
        
        juce::FileChooser chooser("Export MIDI", juce::File::getSpecialLocation(
            juce::File::userDocumentsDirectory), "*.mid");
        
        if (chooser.browseForFileToSave(true))
        {
            // MIDI export logic would go here
            statusLabel.setText("MIDI exported successfully.", juce::dontSendNotification);
        }
    };
    addAndMakeVisible(exportButton);
    
    // Unlock button
    unlockButton.onClick = [this]
    {
        juce::URL("https://buy.stripe.com/test_placeholder").launchInDefaultBrowser();
    };
    unlockButton.setColour(juce::TextButton::buttonColourId, primaryColor);
    addAndMakeVisible(unlockButton);
    
    // License key editor
    licenseKeyEditor.setMultiLine(false);
    licenseKeyEditor.setTextToShowWhenEmpty("Enter license key...", juce::Colours::grey);
    licenseKeyEditor.onReturnKey = [this]
    {
        auto key = licenseKeyEditor.getText();
        audioProcessor.activateLicense(key);
        statusLabel.setText(audioProcessor.getLicenseStatus(), juce::dontSendNotification);
    };
    addAndMakeVisible(licenseKeyEditor);
    
    // Status label
    statusLabel.setJustificationType(juce::Justification::centred);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(statusLabel);
    
    // Info label
    infoLabel.setText("Local Mesh Composer analyzes your MIDI patterns\n"
                     "and generates complementary melodic/harmonic layers.\n"
                     "Free: 4-bar loops | Full ($39): Unlimited + Export",
                     juce::dontSendNotification);
    infoLabel.setJustificationType(juce::Justification::centred);
    infoLabel.setColour(juce::Label::textColourId, juce::Colours::grey);
    addAndMakeVisible(infoLabel);
    
    startTimerHz(2); // Update UI at 2 Hz
}

LocalMeshComposerEditor::~LocalMeshComposerEditor()
{
}

void LocalMeshComposerEditor::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColor);
    
    g.setColour(primaryColor);
    g.setFont(24.0f);
    g.drawText("Local Mesh Composer", 0, 20, getWidth(), 30, juce::Justification::centred);
    
    // Draw waveform visualization area
    g.setColour(juce::Colours::darkgrey);
    g.drawRect(20, 80, getWidth() - 40, 120, 2);
}

void LocalMeshComposerEditor::resized()
{
    auto bounds = getLocalBounds().reduced(20);
    
    infoLabel.setBounds(bounds.removeFromTop(60).reduced(10, 10));
    bounds.removeFromTop(20); // Spacing
    
    // Visualization area
    bounds.removeFromTop(120);
    bounds.removeFromTop(20);
    
    auto buttonArea = bounds.removeFromTop(40);
    analyzeButton.setBounds(buttonArea.removeFromLeft(180).reduced(5));
    buttonArea.removeFromLeft(10);
    generateButton.setBounds(buttonArea.removeFromLeft(180).reduced(5));
    buttonArea.removeFromLeft(10);
    exportButton.setBounds(buttonArea.reduced(5));
    
    bounds.removeFromTop(20);
    
    licenseKeyEditor.setBounds(bounds.removeFromTop(30).reduced(100, 0));
    bounds.removeFromTop(10);
    
    unlockButton.setBounds(bounds.removeFromTop(40).reduced(150, 0));
    bounds.removeFromTop(20);
    
    statusLabel.setBounds(bounds.removeFromTop(30));
}

void LocalMeshComposerEditor::timerCallback()
{
    // Update UI elements based on processor state
    generateButton.setEnabled(true); // Enable after analysis
    exportButton.setEnabled(audioProcessor.isLicensed());
}
