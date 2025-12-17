/*
  ==============================================================================

    MainComponent.h
    Main GUI component and audio processor for ASynth

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "SynthVoice.h"

class MainComponent : public juce::AudioAppComponent,
                      public juce::MidiInputCallback,
                      public juce::MidiKeyboardStateListener,
                      public juce::Slider::Listener,
                      public juce::ComboBox::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    // AudioAppComponent overrides
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    // Component overrides
    void paint(juce::Graphics&) override;
    void resized() override;

    // MidiInputCallback override
    void handleIncomingMidiMessage(juce::MidiInput* source, const juce::MidiMessage& message) override;

    // MidiKeyboardStateListener override
    void handleNoteOn(juce::MidiKeyboardState*, int midiChannel, int midiNoteNumber, float velocity) override;
    void handleNoteOff(juce::MidiKeyboardState*, int midiChannel, int midiNoteNumber, float velocity) override;

    // Slider::Listener override
    void sliderValueChanged(juce::Slider* slider) override;

    // ComboBox::Listener override
    void comboBoxChanged(juce::ComboBox* comboBox) override;

private:
    // Audio processing
    SynthVoice synthVoice;
    juce::MidiBuffer midiBuffer;
    juce::CriticalSection midiBufferLock;

    // MIDI
    juce::MidiKeyboardState keyboardState;
    juce::MidiKeyboardComponent keyboardComponent;
    std::unique_ptr<juce::MidiInput> midiInput;

    // GUI Components - Oscillator Section
    juce::GroupComponent oscillatorGroup;
    juce::ComboBox waveformSelector;
    juce::Label waveformLabel;

    juce::Slider levelSlider;
    juce::Label levelLabel;

    // GUI Components - Noise Section
    juce::GroupComponent noiseGroup;
    juce::Slider noiseSlider;
    juce::Label noiseLabel;

    // GUI Components - Envelope Section
    juce::GroupComponent envelopeGroup;

    juce::Slider attackSlider;
    juce::Label attackLabel;

    juce::Slider decaySlider;
    juce::Label decayLabel;

    juce::Slider sustainSlider;
    juce::Label sustainLabel;

    juce::Slider releaseSlider;
    juce::Label releaseLabel;

    // Visual feedback
    juce::Label titleLabel;
    juce::Label instructionLabel;

    void setupGUI();
    void setupMidi();
    void createSlider(juce::Slider& slider, juce::Label& label, const juce::String& labelText,
                     double min, double max, double defaultValue, double interval = 0.01);

    // Custom colors for hybrid design
    juce::Colour primaryColor;
    juce::Colour secondaryColor;
    juce::Colour backgroundColor;
    juce::Colour textColor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};