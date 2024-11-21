/*
  ==============================================================================

    Parameters.h
    Created: 9 Nov 2024 6:53:16pm
    Author:  Lina, Simon

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

const juce::ParameterID gainParamID { "gain", 1 };

class Parameters
{
public:
    Parameters(juce::AudioProcessorValueTreeState& apvts);

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void prepareToPlay(double sampleRate) noexcept;
    void reset() noexcept;
    void update() noexcept;
    void smoothen() noexcept;
    
    float gain = 0.0f;
    
    
    // Hier noch die sample-rate deklarieren
    //double sampleRate = 0.0; // wird in prepareToPlay gesetzt
    
    //Für dev probehalber hier deklariert
    
    // TAV muss aus samplerate geupdated werden
    static constexpr float tav = 0.01f;
    static constexpr float at = 0.03f;
    static constexpr float rt = 0.003f;
    
    static constexpr float ct = -35;
    static constexpr float cr = 10;
    static constexpr float et = -60;
    static constexpr float er = 0.1;
     
    static constexpr float cs = 1-1/cr; //Compressor Slope
    static constexpr float es = 1-1/er; //Expander Slope
    
    float g = 1; //gain (muss über mehrere Samples und Blöcke gemerkt bleiben und deswegen nicht statisch sein)
    
    
    float  shadow_channelDataL;
    float* shadow_channelDataR;


private:
    juce::AudioParameterFloat* gainParam;
    juce::LinearSmoothedValue<float> gainSmoother;
    
    
    
   
};
