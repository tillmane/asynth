/*
  ==============================================================================

    SynthVoice.h
    Monophonic synthesizer voice with ADSR envelope

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Oscillator.h"

class SynthVoice
{
public:
    SynthVoice();
    ~SynthVoice();

    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);

    // Parameter setters
    void setWaveType(Oscillator::WaveType waveType);
    void setLevel(float level);
    void setNoiseLevel(float level);

    // ADSR parameters
    void setAttack(float attackTimeMs);
    void setDecay(float decayTimeMs);
    void setSustain(float sustainLevel);
    void setRelease(float releaseTimeMs);

private:
    Oscillator oscillator;
    Oscillator noiseOscillator;

    juce::ADSR envelope;
    juce::ADSR::Parameters envelopeParams;

    double sampleRate = 44100.0;

    int currentNote = -1;
    float currentVelocity = 0.0f;
    bool isNoteOn = false;

    float mainLevel = 0.7f;
    float noiseLevel = 0.0f;

    void handleMidiEvent(const juce::MidiMessage& message);
    float midiNoteToFrequency(int midiNote);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthVoice)
};