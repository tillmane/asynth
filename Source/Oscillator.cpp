/*
  ==============================================================================

    Oscillator.cpp
    Oscillator implementation for generating various waveforms

  ==============================================================================
*/

#include "Oscillator.h"

Oscillator::Oscillator()
{
}

Oscillator::~Oscillator()
{
}

void Oscillator::prepareToPlay(double newSampleRate)
{
    sampleRate = newSampleRate;
    updatePhaseIncrement();
    reset();
}

void Oscillator::setFrequency(float newFrequency)
{
    frequency = newFrequency;
    updatePhaseIncrement();
}

void Oscillator::setWaveType(WaveType waveType)
{
    currentWaveType = waveType;
}

void Oscillator::setLevel(float newLevel)
{
    level = juce::jlimit(0.0f, 1.0f, newLevel);
}

float Oscillator::getNextSample()
{
    float sample = 0.0f;

    switch (currentWaveType)
    {
        case Sine:
            sample = generateSine();
            break;
        case Saw:
            sample = generateSaw();
            break;
        case Square:
            sample = generateSquare();
            break;
        case Triangle:
            sample = generateTriangle();
            break;
        case Noise:
            sample = generateNoise();
            break;
    }

    // Update phase for next sample (except for noise)
    if (currentWaveType != Noise)
    {
        phase += phaseIncrement;

        // Wrap phase between 0 and 1
        while (phase >= 1.0f)
            phase -= 1.0f;
    }

    return sample * level;
}

void Oscillator::reset()
{
    phase = 0.0f;
}

float Oscillator::generateSine()
{
    return std::sin(phase * juce::MathConstants<float>::twoPi);
}

float Oscillator::generateSaw()
{
    // Sawtooth wave: rises linearly from -1 to 1
    return 2.0f * phase - 1.0f;
}

float Oscillator::generateSquare()
{
    // Square wave: -1 for first half, +1 for second half
    return phase < 0.5f ? -1.0f : 1.0f;
}

float Oscillator::generateTriangle()
{
    // Triangle wave: rises from -1 to 1 in first half, falls from 1 to -1 in second half
    if (phase < 0.5f)
        return 4.0f * phase - 1.0f;
    else
        return 3.0f - 4.0f * phase;
}

float Oscillator::generateNoise()
{
    // White noise: random values between -1 and 1
    return random.nextFloat() * 2.0f - 1.0f;
}

void Oscillator::updatePhaseIncrement()
{
    phaseIncrement = frequency / static_cast<float>(sampleRate);
}