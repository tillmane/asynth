/*
  ==============================================================================

    MainComponent.cpp
    Main GUI component and audio processor implementation

  ==============================================================================
*/

#include "MainComponent.h"

MainComponent::MainComponent()
    : keyboardComponent(keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    // Set up color scheme for hybrid design
    primaryColor = juce::Colour(0xff4a90e2);      // Modern blue
    secondaryColor = juce::Colour(0xff7b68ee);    // Purple accent
    backgroundColor = juce::Colour(0xff2d2d30);   // Dark gray
    textColor = juce::Colour(0xffcccccc);         // Light gray text

    // Set window size
    setSize(800, 600);

    // Setup GUI components
    setupGUI();

    // Setup MIDI
    setupMidi();

    // Request audio device access
    setAudioChannels(0, 2); // 0 inputs, 2 outputs

    // Add keyboard state listener
    keyboardState.addListener(this);
}

MainComponent::~MainComponent()
{
    keyboardState.removeListener(this);
    shutdownAudio();

    // Clean up MIDI
    if (midiInput != nullptr)
    {
        midiInput->stop();
        midiInput.reset();
    }
}

void MainComponent::setupGUI()
{
    // Title
    titleLabel.setText("ASynth - Virtual Analog Synthesizer", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, primaryColor);
    titleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel);

    // Instruction
    instructionLabel.setText("Play notes using your computer keyboard (Z-M = white keys, S-J = black keys) or MIDI input",
                            juce::dontSendNotification);
    instructionLabel.setFont(juce::Font(12.0f));
    instructionLabel.setColour(juce::Label::textColourId, textColor);
    instructionLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(instructionLabel);

    // Oscillator Group
    oscillatorGroup.setText("Oscillator");
    oscillatorGroup.setColour(juce::GroupComponent::outlineColourId, primaryColor);
    oscillatorGroup.setColour(juce::GroupComponent::textColourId, primaryColor);
    addAndMakeVisible(oscillatorGroup);

    // Waveform selector
    waveformLabel.setText("Waveform", juce::dontSendNotification);
    waveformLabel.setColour(juce::Label::textColourId, textColor);
    addAndMakeVisible(waveformLabel);

    waveformSelector.addItem("Sine", 1);
    waveformSelector.addItem("Saw", 2);
    waveformSelector.addItem("Square", 3);
    waveformSelector.addItem("Triangle", 4);
    waveformSelector.setSelectedId(1);
    waveformSelector.addListener(this);
    waveformSelector.setColour(juce::ComboBox::backgroundColourId, backgroundColor.brighter(0.1f));
    waveformSelector.setColour(juce::ComboBox::textColourId, textColor);
    waveformSelector.setColour(juce::ComboBox::outlineColourId, primaryColor);
    addAndMakeVisible(waveformSelector);

    // Level slider
    createSlider(levelSlider, levelLabel, "Level", 0.0, 1.0, 0.7);

    // Noise Group
    noiseGroup.setText("Noise Generator");
    noiseGroup.setColour(juce::GroupComponent::outlineColourId, primaryColor);
    noiseGroup.setColour(juce::GroupComponent::textColourId, primaryColor);
    addAndMakeVisible(noiseGroup);

    // Noise level
    createSlider(noiseSlider, noiseLabel, "Noise Mix", 0.0, 1.0, 0.0);

    // Envelope Group
    envelopeGroup.setText("ADSR Envelope");
    envelopeGroup.setColour(juce::GroupComponent::outlineColourId, secondaryColor);
    envelopeGroup.setColour(juce::GroupComponent::textColourId, secondaryColor);
    addAndMakeVisible(envelopeGroup);

    // ADSR sliders
    createSlider(attackSlider, attackLabel, "Attack", 1.0, 1000.0, 10.0, 1.0);
    createSlider(decaySlider, decayLabel, "Decay", 1.0, 1000.0, 100.0, 1.0);
    createSlider(sustainSlider, sustainLabel, "Sustain", 0.0, 1.0, 0.7);
    createSlider(releaseSlider, releaseLabel, "Release", 1.0, 2000.0, 300.0, 1.0);

    // Keyboard component
    keyboardComponent.setColour(juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colours::white);
    keyboardComponent.setColour(juce::MidiKeyboardComponent::blackNoteColourId, juce::Colours::black);
    keyboardComponent.setColour(juce::MidiKeyboardComponent::keySeparatorLineColourId, juce::Colours::grey);
    keyboardComponent.setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId, primaryColor.withAlpha(0.8f));
    keyboardComponent.setColour(juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, primaryColor.withAlpha(0.3f));
    addAndMakeVisible(keyboardComponent);
}

void MainComponent::createSlider(juce::Slider& slider, juce::Label& label, const juce::String& labelText,
                                double min, double max, double defaultValue, double interval)
{
    label.setText(labelText, juce::dontSendNotification);
    label.setColour(juce::Label::textColourId, textColor);
    addAndMakeVisible(label);

    slider.setSliderStyle(juce::Slider::Rotary);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    slider.setRange(min, max, interval);
    slider.setValue(defaultValue);
    slider.addListener(this);

    // Style the slider with hybrid design
    slider.setColour(juce::Slider::rotarySliderFillColourId, primaryColor);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, backgroundColor.brighter(0.2f));
    slider.setColour(juce::Slider::thumbColourId, secondaryColor);
    slider.setColour(juce::Slider::textBoxTextColourId, textColor);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, backgroundColor);
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

    addAndMakeVisible(slider);
}

void MainComponent::setupMidi()
{
    // Get list of MIDI inputs
    auto midiInputs = juce::MidiInput::getAvailableDevices();

    // Open first available MIDI input
    if (!midiInputs.isEmpty())
    {
        midiInput = juce::MidiInput::openDevice(midiInputs[0].identifier, this);
        if (midiInput != nullptr)
        {
            midiInput->start();
        }
    }
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    synthVoice.prepareToPlay(sampleRate, samplesPerBlockExpected);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    bufferToFill.clearActiveBufferRegion();

    // Create a MIDI buffer for this audio block
    juce::MidiBuffer incomingMidi;

    // Add any MIDI messages from the keyboard component
    keyboardState.processNextMidiBuffer(incomingMidi, 0, bufferToFill.numSamples, true);

    // Add any incoming MIDI messages
    {
        juce::ScopedLock lock(midiBufferLock);
        incomingMidi.addEvents(midiBuffer, 0, bufferToFill.numSamples, 0);
        midiBuffer.clear();
    }

    // Process the audio block
    juce::AudioBuffer<float> buffer(*bufferToFill.buffer);
    synthVoice.processBlock(buffer, incomingMidi);
}

void MainComponent::releaseResources()
{
}

void MainComponent::paint(juce::Graphics& g)
{
    // Fill background with gradient
    g.fillAll(backgroundColor);

    // Add subtle gradient overlay
    juce::ColourGradient gradient(backgroundColor.brighter(0.1f), 0, 0,
                                 backgroundColor, 0, static_cast<float>(getHeight()), false);
    g.setGradientFill(gradient);
    g.fillRect(getLocalBounds());
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds().reduced(10);

    // Title and instruction
    titleLabel.setBounds(bounds.removeFromTop(30));
    instructionLabel.setBounds(bounds.removeFromTop(20));

    bounds.removeFromTop(10);

    // Top section for controls
    auto controlSection = bounds.removeFromTop(300);

    // Oscillator section (left)
    auto oscBounds = controlSection.removeFromLeft(200);
    oscillatorGroup.setBounds(oscBounds);

    auto oscInner = oscBounds.reduced(10).withTrimmedTop(20);
    waveformLabel.setBounds(oscInner.removeFromTop(20));
    waveformSelector.setBounds(oscInner.removeFromTop(30));
    oscInner.removeFromTop(10);
    levelLabel.setBounds(oscInner.removeFromTop(20));
    levelSlider.setBounds(oscInner.removeFromTop(80));

    // Noise section (middle-left)
    auto noiseBounds = controlSection.removeFromLeft(150);
    noiseGroup.setBounds(noiseBounds);

    auto noiseInner = noiseBounds.reduced(10).withTrimmedTop(20);
    noiseLabel.setBounds(noiseInner.removeFromTop(20));
    noiseSlider.setBounds(noiseInner.removeFromTop(80));

    // Envelope section (right)
    auto envBounds = controlSection;
    envelopeGroup.setBounds(envBounds);

    auto envInner = envBounds.reduced(10).withTrimmedTop(20);
    auto adsrRow = envInner.removeFromTop(100);

    auto sliderWidth = adsrRow.getWidth() / 4;

    auto attackBounds = adsrRow.removeFromLeft(sliderWidth);
    attackLabel.setBounds(attackBounds.removeFromTop(20));
    attackSlider.setBounds(attackBounds);

    auto decayBounds = adsrRow.removeFromLeft(sliderWidth);
    decayLabel.setBounds(decayBounds.removeFromTop(20));
    decaySlider.setBounds(decayBounds);

    auto sustainBounds = adsrRow.removeFromLeft(sliderWidth);
    sustainLabel.setBounds(sustainBounds.removeFromTop(20));
    sustainSlider.setBounds(sustainBounds);

    auto releaseBounds = adsrRow;
    releaseLabel.setBounds(releaseBounds.removeFromTop(20));
    releaseSlider.setBounds(releaseBounds);

    // Keyboard at bottom
    bounds.removeFromTop(20);
    keyboardComponent.setBounds(bounds);
}

void MainComponent::handleIncomingMidiMessage(juce::MidiInput* source, const juce::MidiMessage& message)
{
    // Add incoming MIDI messages to buffer (thread-safe)
    juce::ScopedLock lock(midiBufferLock);
    midiBuffer.addEvent(message, 0);
}

void MainComponent::handleNoteOn(juce::MidiKeyboardState*, int midiChannel, int midiNoteNumber, float velocity)
{
    // Keyboard component handles this automatically through processNextMidiBuffer
}

void MainComponent::handleNoteOff(juce::MidiKeyboardState*, int midiChannel, int midiNoteNumber, float velocity)
{
    // Keyboard component handles this automatically through processNextMidiBuffer
}

void MainComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &levelSlider)
    {
        synthVoice.setLevel(static_cast<float>(slider->getValue()));
    }
    else if (slider == &noiseSlider)
    {
        synthVoice.setNoiseLevel(static_cast<float>(slider->getValue()));
    }
    else if (slider == &attackSlider)
    {
        synthVoice.setAttack(static_cast<float>(slider->getValue()));
    }
    else if (slider == &decaySlider)
    {
        synthVoice.setDecay(static_cast<float>(slider->getValue()));
    }
    else if (slider == &sustainSlider)
    {
        synthVoice.setSustain(static_cast<float>(slider->getValue()));
    }
    else if (slider == &releaseSlider)
    {
        synthVoice.setRelease(static_cast<float>(slider->getValue()));
    }
}

void MainComponent::comboBoxChanged(juce::ComboBox* comboBox)
{
    if (comboBox == &waveformSelector)
    {
        int selection = comboBox->getSelectedId();
        switch (selection)
        {
            case 1:
                synthVoice.setWaveType(Oscillator::Sine);
                break;
            case 2:
                synthVoice.setWaveType(Oscillator::Saw);
                break;
            case 3:
                synthVoice.setWaveType(Oscillator::Square);
                break;
            case 4:
                synthVoice.setWaveType(Oscillator::Triangle);
                break;
        }
    }
}