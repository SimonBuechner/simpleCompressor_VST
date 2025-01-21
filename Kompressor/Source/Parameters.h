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
    static constexpr float T_tav = 0.01f; // Glättungsfenster 10ms
    
    
    float g_L = 1; //gain (muss über mehrere Samples und Blöcke gemerkt bleiben und deswegen nicht statisch sein)
    float g_R = 1;
    
    float compThreshold;
    float compRatio;
    float expThreshold;
    float expRatio;
    
    //check time with samplerate
    float attackTime;
    float releaseTime;
    
    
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
