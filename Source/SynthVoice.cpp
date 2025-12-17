/*
  ==============================================================================

    SynthVoice.cpp
    Monophonic synthesizer voice implementation

  ==============================================================================
*/

#include "SynthVoice.h"

SynthVoice::SynthVoice()
{
    // Initialize envelope with default ADSR values
    envelopeParams.attack = 0.01f;
    envelopeParams.decay = 0.1f;
    envelopeParams.sustain = 0.7f;
    envelopeParams.release = 0.3f;

    // Set noise oscillator to always generate noise
    noiseOscillator.setWaveType(Oscillator::Noise);
}

SynthVoice::~SynthVoice()
{
}

void SynthVoice::prepareToPlay(double newSampleRate, int samplesPerBlock)
{
    sampleRate = newSampleRate;

    oscillator.prepareToPlay(sampleRate);
    noiseOscillator.prepareToPlay(sampleRate);

    envelope.setSampleRate(sampleRate);
    envelope.setParameters(envelopeParams);
}

void SynthVoice::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // Process MIDI messages
    for (const auto metadata : midiMessages)
    {
        handleMidiEvent(metadata.getMessage());
    }

    // Generate audio
    auto* leftChannel = buffer.getWritePointer(0);
    auto* rightChannel = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        // Get oscillator samples
        float oscSample = oscillator.getNextSample() * mainLevel;
        float noiseSample = noiseOscillator.getNextSample() * noiseLevel;

        // Mix oscillator and noise
        float mixedSample = oscSample + noiseSample;

        // Apply envelope
        float envelopeValue = envelope.getNextSample();
        float outputSample = mixedSample * envelopeValue * currentVelocity;

        // Write to output channels
        leftChannel[sample] = outputSample;
        if (rightChannel != nullptr)
            rightChannel[sample] = outputSample;
    }
}

void SynthVoice::handleMidiEvent(const juce::MidiMessage& message)
{
    if (message.isNoteOn())
    {
        currentNote = message.getNoteNumber();
        currentVelocity = message.getFloatVelocity();
        isNoteOn = true;

        // Set oscillator frequency based on MIDI note
        float frequency = midiNoteToFrequency(currentNote);
        oscillator.setFrequency(frequency);

        // Trigger envelope
        envelope.noteOn();
    }
    else if (message.isNoteOff())
    {
        if (message.getNoteNumber() == currentNote)
        {
            isNoteOn = false;
            envelope.noteOff();
        }
    }
    else if (message.isAllNotesOff() || message.isAllSoundOff())
    {
        isNoteOn = false;
        envelope.noteOff();
        currentNote = -1;
    }
}

float SynthVoice::midiNoteToFrequency(int midiNote)
{
    // Convert MIDI note number to frequency in Hz
    // A4 (MIDI note 69) = 440 Hz
    return 440.0f * std::pow(2.0f, (midiNote - 69) / 12.0f);
}

void SynthVoice::setWaveType(Oscillator::WaveType waveType)
{
    oscillator.setWaveType(waveType);
}

void SynthVoice::setLevel(float level)
{
    mainLevel = juce::jlimit(0.0f, 1.0f, level);
}

void SynthVoice::setNoiseLevel(float level)
{
    noiseLevel = juce::jlimit(0.0f, 1.0f, level);
}

void SynthVoice::setAttack(float attackTimeMs)
{
    envelopeParams.attack = attackTimeMs / 1000.0f;
    envelope.setParameters(envelopeParams);
}

void SynthVoice::setDecay(float decayTimeMs)
{
    envelopeParams.decay = decayTimeMs / 1000.0f;
    envelope.setParameters(envelopeParams);
}

void SynthVoice::setSustain(float sustainLevel)
{
    envelopeParams.sustain = juce::jlimit(0.0f, 1.0f, sustainLevel);
    envelope.setParameters(envelopeParams);
}

void SynthVoice::setRelease(float releaseTimeMs)
{
    envelopeParams.release = releaseTimeMs / 1000.0f;
    envelope.setParameters(envelopeParams);
}