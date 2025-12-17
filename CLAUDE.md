# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a Virtual Analog Synthesizer project in its initial stage, designed to help musicians learn the fundamentals of analog synthesizers through an interactive GUI application.

## Technology Stack

- **Language**: C++
- **Framework**: JUCE (audio application framework)
- **License**: MIT

## Project Status

The repository is in the initial setup phase with no source code implemented yet. The planned implementation will include:

1. Initial MVP: Basic oscillator with level controls, waveform selection, and noise generator
2. Future iterations: Additional synthesizer controls added incrementally to demonstrate sound synthesis concepts

## Development Setup

Since this is a JUCE-based project, future development will require:

1. **JUCE Framework Setup**: Download and install JUCE from https://juce.com
2. **Build System**: Use either Projucer (JUCE's project management tool) or CMake with JUCE modules
3. **IDE**: Any C++ IDE that supports JUCE projects (Visual Studio, Xcode, CLion, etc.)

## Common Development Tasks

### Building the Project

#### Prerequisites
1. Download JUCE from https://juce.com/get-juce/download
2. Extract JUCE to a known location (e.g., `~/JUCE` on Linux/Mac, `C:/JUCE` on Windows)

#### Using Projucer (Recommended)
1. Open the Projucer application from your JUCE installation
2. Open `ASynth.jucer` from this repository
3. Update the JUCE modules path:
   - Click on the gear icon (Settings)
   - Set "Path to JUCE" to your JUCE installation directory
4. Select your platform exporter (Linux Makefile, Visual Studio, Xcode)
5. Click "Save and Open in IDE" or use the export button
6. Build using your IDE or command line:
   - Linux: `cd Builds/LinuxMakefile && make CONFIG=Release`
   - Windows: Open in Visual Studio and build
   - macOS: Open in Xcode and build

#### Manual Build (Linux)
If you prefer command-line building without opening Projucer GUI:
```bash
# Set JUCE path (adjust to your installation)
export JUCE_PATH=~/JUCE

# Generate makefiles using Projucer command line
$JUCE_PATH/Projucer --resave ASynth.jucer

# Build the project
cd Builds/LinuxMakefile
make CONFIG=Release -j4

# Run the synthesizer
./build/ASynth
```

### Project Structure (Recommended)
```
Source/
  ├── PluginProcessor.cpp/h  # Audio processing logic
  ├── PluginEditor.cpp/h     # GUI components
  ├── Oscillator.cpp/h        # Oscillator implementation
  └── SynthVoice.cpp/h        # Voice management
```

## Key Implementation Considerations

- **Audio Thread Safety**: JUCE audio callbacks run on a real-time thread - avoid allocations and locks in audio processing code
- **Parameter Management**: Use JUCE's AudioProcessorValueTreeState for parameter handling
- **GUI Updates**: Use Timer callbacks or AsyncUpdater for thread-safe GUI updates from audio thread

## Initial Development Goals

The first implementation should focus on:
1. Setting up the JUCE project structure
2. Creating a basic audio processor plugin
3. Implementing a simple oscillator with selectable waveforms (sine, saw, square, triangle)
4. Adding level/volume control
5. Implementing a noise generator
6. Creating a clean, educational GUI that clearly shows signal flow