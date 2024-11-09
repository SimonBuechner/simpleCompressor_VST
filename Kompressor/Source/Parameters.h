/*
  ==============================================================================

    Parameters.h
    Created: 9 Nov 2024 3:37:52pm
    Author:  Simon Buechner

  ==============================================================================
*/

#pragma once

class Parameters
{
public:
    void prepareToPlay(double sampleRate) noexcept;

    float gain = 0.0f;

private:
    juce::AudioParameterFloat* gainParam;

};