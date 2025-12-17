/*
  ==============================================================================

    Oscillator.h
    Oscillator class for generating various waveforms

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class Oscillator
{
public:
    enum WaveType
    {
        Sine,
        Saw,
        Square,
        Triangle,
        Noise
    };

    Oscillator();
    ~Oscillator();

    void prepareToPlay(double sampleRate);
    void setFrequency(float frequency);
    void setWaveType(WaveType waveType);
    void setLevel(float level);

    float getNextSample();
    void reset();

private:
    float frequency = 440.0f;
    float level = 0.5f;
    float phase = 0.0f;
    float phaseIncrement = 0.0f;
    double sampleRate = 44100.0;
    WaveType currentWaveType = Sine;

    juce::Random random;

    float generateSine();
    float generateSaw();
    float generateSquare();
    float generateTriangle();
    float generateNoise();

    void updatePhaseIncrement();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Oscillator)
};