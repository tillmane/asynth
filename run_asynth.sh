#!/bin/bash

# ASynth Launcher Script for WSL
# Ensures proper audio routing through PulseAudio

# Set up audio environment for WSL
export PULSE_SERVER=unix:/mnt/wslg/PulseServer
export ALSA_CARD=pulse

# Navigate to build directory
cd /home/tillm/prj/asynth/Builds/LinuxMakefile

# Launch ASynth
echo "Starting ASynth Virtual Analog Synthesizer..."
echo "Use mouse to click piano keys or keyboard keys A-K to play notes"
echo "Press Ctrl+C in terminal to quit"
echo ""

./build/ASynth