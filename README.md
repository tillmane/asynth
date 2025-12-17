# ASynth - Virtual Analog Synthesizer

An educational synthesizer application designed to help musicians learn the fundamentals of analog synthesis through an interactive GUI. Built with JUCE framework for cross-platform audio development.

## Current Capabilities

### Sound Generation
- **Multi-Waveform Oscillator**:
  - Sine wave - Pure fundamental tone
  - Sawtooth wave - Rich in harmonics, classic synth sound
  - Square wave - Hollow, woody character
  - Triangle wave - Soft, flute-like tone
- **White Noise Generator**: Adjustable mix level for texture and percussion sounds
- **Polyphonic Playback**: Play multiple notes simultaneously

### Sound Shaping
- **ADSR Envelope Generator**:
  - Attack (0-5 seconds): Note fade-in time
  - Decay (0-5 seconds): Initial falloff time
  - Sustain (0-1 level): Held note level
  - Release (0-5 seconds): Note fade-out time
- **Level Controls**: Independent volume for oscillator and noise

### User Interface
- **Virtual Piano Keyboard**: On-screen clickable piano keys
- **Real-time Visual Feedback**: See which notes are being played
- **Hybrid Design**: Modern interface with classic analog synthesizer aesthetics
- **Color-coded Controls**: Intuitive visual organization

### Input Methods
- **Computer Keyboard**: Play notes using your QWERTY keyboard (A-K keys for white notes)
- **Mouse Input**: Click virtual piano keys
- **MIDI Support**: Connect external MIDI keyboards (auto-detected)

## System Requirements

### Build Dependencies

#### JUCE Framework (Required)
- **Version**: 8.0.12 or later
- **Download**: https://juce.com/get-juce/download
- **Installation**: Extract to `~/JUCE` (Linux/Mac) or `C:/JUCE` (Windows)

#### Linux/WSL Dependencies
```bash
# Development packages (required for building)
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    g++ \
    make \
    libfreetype6-dev \
    libx11-dev \
    libxinerama-dev \
    libxrandr-dev \
    libxcursor-dev \
    libxcomposite-dev \
    mesa-common-dev \
    libasound2-dev \
    libjack-jackd2-dev \
    libgtk-3-dev \
    libwebkit2gtk-4.1-dev \
    libcurl4-openssl-dev \
    libfontconfig1-dev

# Audio runtime packages (required for sound output)
sudo apt-get install -y \
    pulseaudio \
    pulseaudio-utils \
    libasound2-plugins \
    alsa-utils
```

#### macOS Dependencies
- Xcode Command Line Tools: `xcode-select --install`
- No additional packages needed

#### Windows Dependencies
- Visual Studio 2019 or later with C++ desktop development workload
- No additional packages needed

## Building ASynth

### Prerequisites
1. Install JUCE 8.0.12 or later
2. Install system dependencies (see above)
3. Clone this repository

### Linux/WSL Build Instructions

```bash
# 1. Set JUCE path (adjust to your installation)
export JUCE_PATH=~/JUCE

# 2. Generate makefiles using Projucer
$JUCE_PATH/Projucer --resave ASynth.jucer

# 3. Build the project
cd Builds/LinuxMakefile
make CONFIG=Release -j4

# 4. Run ASynth (WSL users see audio setup below)
./build/ASynth
```

### macOS Build Instructions

```bash
# Using Projucer
~/JUCE/Projucer --resave ASynth.jucer
cd Builds/MacOSX
xcodebuild -configuration Release

# Or open in Xcode
open ASynth.xcodeproj
# Then build with Cmd+B
```

### Windows Build Instructions

1. Open `ASynth.jucer` in Projucer
2. Select "Visual Studio 2019" exporter
3. Click "Save and Open in IDE"
4. Build solution in Visual Studio (Ctrl+Shift+B)
5. Run from Visual Studio or find executable in `Builds/VisualStudio2019/x64/Release/`

## Running ASynth

### Standard Launch
```bash
# Linux/macOS
cd Builds/LinuxMakefile
./build/ASynth

# Windows
Builds\VisualStudio2019\x64\Release\ASynth.exe
```

### WSL Audio Configuration

WSL requires special configuration for audio to work properly:

1. **Create ALSA configuration** (`~/.asoundrc`):
```
pcm.!default {
    type pulse
    server unix:/mnt/wslg/PulseServer
}

ctl.!default {
    type pulse
    server unix:/mnt/wslg/PulseServer
}
```

2. **Use the provided launch script**:
```bash
./run_asynth.sh
```

Or manually set environment variables:
```bash
export PULSE_SERVER=unix:/mnt/wslg/PulseServer
export ALSA_CARD=pulse
./build/ASynth
```

## How to Use ASynth

### Playing Notes
- **Mouse**: Click on the virtual piano keys
- **Keyboard Mapping**:
  - White keys: A, S, D, F, G, H, J, K
  - Black keys: W, E, T, Y, U
- **MIDI**: Connect any MIDI keyboard (automatically detected)

### Sound Design Tips
1. **Start Simple**: Begin with sine wave and adjust ADSR
2. **Add Harmonics**: Switch to saw or square for richer tones
3. **Shape the Sound**: Use envelope to create plucks, pads, or leads
4. **Add Texture**: Mix in noise for breath or percussion sounds
5. **Experiment**: Each waveform responds differently to envelope settings

### Control Reference
- **Waveform Selector**: Changes oscillator wave shape
- **Oscillator Level**: Main volume control (0-100%)
- **Noise Level**: White noise mix amount (0-100%)
- **Attack**: Time to reach full volume (0-5 seconds)
- **Decay**: Time to fall to sustain level (0-5 seconds)
- **Sustain**: Level while key is held (0-100%)
- **Release**: Time to fade out after key release (0-5 seconds)

## Troubleshooting

### No Sound in WSL
1. Check Windows Volume Mixer - ensure WSL/WSLg is not muted
2. Install required audio packages: `sudo apt-get install pulseaudio pulseaudio-utils libasound2-plugins`
3. Test audio: `PULSE_SERVER=/mnt/wslg/PulseServer speaker-test -t sine -f 440 -l 1`
4. Use the provided `run_asynth.sh` script

### Build Errors
- **Missing headers**: Install all development dependencies listed above
- **JUCE not found**: Ensure JUCE_PATH is set correctly
- **Version mismatch**: Use JUCE 8.0.12 or later

### MIDI Not Working
- Linux: Check ALSA MIDI with `aconnect -l`
- All platforms: MIDI keyboard must be connected before starting ASynth

## Educational Purpose

ASynth is designed to teach fundamental concepts of analog synthesis:

- **Waveforms and Timbre**: Understand how wave shape affects sound character
- **Envelope Shaping**: Learn how ADSR controls sound evolution over time
- **Subtractive Synthesis**: Start with harmonically rich waves and shape them
- **Signal Flow**: Visualize the path from oscillator through envelope to output
- **Sound Design**: Develop intuition for creating different instrument sounds

## Project Structure

```
ASynth/
├── Source/                  # C++ source files
│   ├── Main.cpp            # Application entry point
│   ├── MainComponent.*     # Main UI and audio controller
│   ├── Oscillator.*        # Waveform generation
│   ├── SynthVoice.*        # Voice management and mixing
│   └── NoiseOscillator.*   # Noise generation
├── Builds/                 # Platform-specific build files
│   ├── LinuxMakefile/      # Linux build
│   ├── MacOSX/            # macOS Xcode project
│   └── VisualStudio2019/  # Windows VS project
├── JuceLibraryCode/       # JUCE framework integration
├── ASynth.jucer           # JUCE project configuration
└── run_asynth.sh          # WSL launch script
```

## Contributing

Contributions are welcome! Areas for improvement:
- Additional waveforms (pulse width modulation, wavetables)
- Filters (low-pass, high-pass, band-pass)
- LFO modulation
- Effects (reverb, delay, chorus)
- Preset management
- Recording capabilities

## License

MIT License - See LICENSE file for details

## Acknowledgments

- Built with [JUCE Framework](https://juce.com/) - Cross-platform audio development framework
- Inspired by classic analog synthesizers like the Minimoog and Roland SH-101
- Created as an educational tool for musicians learning synthesis