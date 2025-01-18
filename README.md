# EXPCompressor

<img src="img/EXPCompressor.png" alt="EXPCompressor" width="400"/>


## Description
This repository contains a basic Compressor and Expander VST Plugin developed using the JUCE framework. The plugin provides dynamic audio processing tools for use in any Digital Audio Workstation (DAW) that supports VST plugins.

## Features

Controls:

- Compressor Threshold
- Compressor Ratio
- Expander Threshold
- Expander Ratio
- Attack Time
- Release Time
- Make-up Gain

Meters:

- Input Gain
- Reduction Gain
- Output Gain



##Compatibility

The plugin is designed to work on both macOS and Windows platforms. However, it has only been tested on macOS.

The plugin can be used in any DAW that accepts VST plugins.


## Installation

1. Clone the repository:

```git clone <https://git.iem.at/s12401618/audio-datenanalyse-kompressor.git>```

2. Open the project in Xcode (for mac) or VSCode (for Windows).

3. Build the plugin project to generate the VST plugin file.

4. Load the plugin in your DAW and start using the EXPcompressor.


## Usage

### Compressor:
    A compressor reduces the dynamic range of an audio signal by attenuating loud parts while leaving quieter parts unaffected (up to a defined threshold). This helps to even out volume inconsistencies and makes the sound more controlled and polished. Key parameters include:
    - Threshold: The level above which the signal is compressed.
    - Ratio: Determines the amount of compression applied (e.g., 4:1 means for every 4 dB above the threshold, only 1 dB comes out).
    - Attack: The time it takes for compression to start after the signal exceeds the threshold.
    - Release: The time it takes for the compression to stop after the signal drops below the threshold.
    - Make-up Gain: Boosts the compressed signal to compensate for volume loss.

### Expander:
    An expander increases the dynamic range of an audio signal by attenuating signals below a certain threshold. It makes quiet parts quieter, useful for reducing noise or adding contrast to the sound. Key parameters include:
    - Threshold: The level below which the signal is expanded.
    - Ratio: Defines the degree of expansion (e.g., 1:2 means a 1 dB reduction below the threshold results in a 2 dB reduction in output).
    - Attack and Release: Control how quickly the expansion is applied and released.

Both tools are essential in audio production for managing dynamics and enhancing the clarity and balance of audio signals.
Use examples liberally, and show the expected output if you can. It's helpful to have inline the smallest example of usage that you can demonstrate, while providing links to more sophisticated examples if they are too long to reasonably include in the README.

## Development Process

### MATLAB Prototype

Initially, a sketch of the code was tested in MATLAB to better understand the behavior and implementation of compressor and expander algorithms. The MATLAB prototype was based on example code from Udo Zölzer’s book "DAFX: Digital Audio Effects" (Chapter 4, Non-Linear Processing, p. 110-113).

### JUCE Implementation

Using the insights gained from the MATLAB prototype, the compressor and expander functionality was implemented as a new JUCE audio project. Additional features such as rotary knobs and meters were also added to provide user-friendly controls and visual feedback.

## Authors
- Simon Büchner (https://git.iem.at/s12430485)
- Lina Campanella (https://git.iem.at/s12401618)

## License
For open source projects, say how it is licensed.

## Acknowledgments

This project was used for an exploration within the 'audio data analysis' seminar at the IEM, under the supervision of Alois Sontacchi.


