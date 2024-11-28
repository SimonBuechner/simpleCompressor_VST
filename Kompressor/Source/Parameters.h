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

const juce::ParameterID compThresholdID { "compThreshold", 1 };
const juce::ParameterID compRatioID { "compRatio", 1 };
const juce::ParameterID expThresholdID { "expThreshold", 1 };
const juce::ParameterID expRatioID { "expRatio", 1 };

const juce::ParameterID attackTimeID { "attackTime", 1 };
const juce::ParameterID releaseTimeID { "releaseTime", 1 };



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
    
    
    
    // TAV muss aus samplerate geupdated werden
    static constexpr float tav = 0.01f;
    
    //static constexpr float at = 0.03f;
    //static constexpr float rt = 0.003f;
    //static constexpr float ct = -35;
    //static constexpr float cr = 10;
    //static constexpr float et = -60;
    //static constexpr float er = 0.1;
     
    //static constexpr float cs = 1-1/cr; //Compressor Slope
    //static constexpr float es = 1-1/er; //Expander Slope
    
    float g = 1; //gain (muss über mehrere Samples und Blöcke gemerkt bleiben und deswegen nicht statisch sein)
    float compThreshold = -35;
    float compRatio = 10;
    float compRatio = 10;
    float expThreshold = -60;
    float expRatio = 0.1;
    
    //check time with samplerate
    float attackTime = 0.03f;
    float releaseTime = 0.003f;
    
    
    
    
    //float  shadow_channelDataL;
    //float* shadow_channelDataR;


private:
    juce::AudioParameterFloat* gainParam;
    juce::LinearSmoothedValue<float> gainSmoother;
    
    
    juce::AudioParameterFloat* compThresholdParam;
    juce::LinearSmoothedValue<float> compThresholdSmoother;
    
    juce::AudioParameterFloat* compRatioParam;
    juce::LinearSmoothedValue<float> compRatioSmoother;
    
    juce::AudioParameterFloat* expThresholdParam;
    juce::LinearSmoothedValue<float> expThresholdSmoother;
    
    juce::AudioParameterFloat* expRatioParam;
    juce::LinearSmoothedValue<float> expRatioSmoother;
    
    
    juce::AudioParameterFloat* attackTimeParam;
    juce::LinearSmoothedValue<float> attackTimeSmoother;

    juce::AudioParameterFloat* releaseTimeParam;
    juce::LinearSmoothedValue<float> releaseTimeSmoother;
    
   
};
