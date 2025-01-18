# EXPCompressor

<img src="img/EXPCompressor.png" alt="EXPCompressor" width="400"/>


## Description
Let people know what your project can do specifically. Provide context and add a link to any reference visitors might be unfamiliar with. A list of Features or a Background subsection can also be added here. If there are alternatives to your project, this is a good place to list differentiating factors.

This repository contains a Compressor and Expander VST Plugin developed using the JUCE framework. The project is the result of collaborative work by Lina Campanella and Simon Büchner. The plugin provides dynamic audio processing tools for use in any Digital Audio Workstation (DAW) that supports VST plugins.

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


## Visuals
This is what the Plug in looks like:



## Installation

1. Clone the repository:

```git clone <https://git.iem.at/s12401618/audio-datenanalyse-kompressor.git>```

2. Open the project in Xcode (for mac) or VSCode (for Windows).

3. Build the plugin project to generate the VST plugin file.

4. Load the plugin in your DAW and start using the EXPcompressor.

## Usage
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


