/*
  ==============================================================================

    Parameters.cpp
    Created: 9 Nov 2024 6:53:35pm
    Author:  Lina, Simon

  ==============================================================================
*/
#include "Parameters.h"

static juce::String stringFromMilliseconds(float value, int)
{
    if (value < 10.0f) {
            return juce::String(value, 2) + " ms";
    } else if (value < 100.0f) {
            return juce::String(value, 1) + " ms";
    } else if (value < 1000.0f) {
            return juce::String(int(value)) + " ms";
    } else {
            return juce::String(value * 0.001f, 2) + " s";
    }
}


static juce::String stringFromDecibels(float value, int)
{
    return juce::String(value, 1) + " dB";
}

static juce::String stringFromRatio(float value, int)
{
    return juce::String(value, 2);
}



template<typename T>
static void castParameter(juce::AudioProcessorValueTreeState& apvts,
                          const juce::ParameterID& id, T& destination)
{
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID()));
    jassert(destination);  // parameter does not exist or wrong type
}




Parameters::Parameters(juce::AudioProcessorValueTreeState& apvts)
{
    castParameter(apvts, gainParamID, gainParam);
    castParameter(apvts, compThresholdID, compThresholdParam);
    
    
    castParameter(apvts, compRatioID, compRatioParam);
    castParameter(apvts, expThresholdID, expThresholdParam);
    castParameter(apvts, expRatioID, expRatioParam);
    castParameter(apvts, attackTimeID, attackTimeParam);
    castParameter(apvts, releaseTimeID, releaseTimeParam);
     
}

juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        gainParamID,
        "Makeup Gain",
        juce::NormalisableRange<float> { -12.0f, 36.0f },
        0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        compThresholdID,
        "Compressor Threshold",
        juce::NormalisableRange<float> { -80.0f, 0.0f },
        0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        compRatioID,
        "Compressor Ratio",
        juce::NormalisableRange<float> { 1.0f, 30.0f, 0.1f, 0.25f },
        1.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromRatio)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        expThresholdID,
        "Expander Threshold",
        juce::NormalisableRange<float> { -80.0f, 0.0f },
        -40.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromDecibels)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        expRatioID,
        "Expander Ratio",
        juce::NormalisableRange<float> { 0.0f, 1.0f },
        1.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromRatio)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        attackTimeID,
        "Attack Time",
        juce::NormalisableRange<float> { 0.1f, 1000.0f, 0.01f, 0.25f },
        10.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromMilliseconds)));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        releaseTimeID,
        "Release Time",
        juce::NormalisableRange<float> { 1.0f, 1500.0f, 0.01f, 0.25f },
        40.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction(stringFromMilliseconds)));
     

    return layout;
}

void Parameters::prepareToPlay(double sampleRate) noexcept
{
    double duration = 0.02;
    gainSmoother.reset(sampleRate, duration);
    
    compThresholdSmoother.reset(sampleRate, duration);
    
    compRatioSmoother.reset(sampleRate, duration);
    expThresholdSmoother.reset(sampleRate, duration);
    expRatioSmoother.reset(sampleRate, duration);
    
    attackTimeSmoother.reset(sampleRate, duration);
    releaseTimeSmoother.reset(sampleRate, duration);
    
}

void Parameters::reset() noexcept
{
    gain = 0.0f;
    gainSmoother.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gainParam->get()));
    
    
    //in ms?
    compThreshold = 0.0f;
    compThresholdSmoother.setCurrentAndTargetValue(compThresholdParam->get());
    
    compRatio = 1.0f;
    compRatioSmoother.setCurrentAndTargetValue(compRatioParam->get());

    expThreshold = -40.0f;
    expThresholdSmoother.setCurrentAndTargetValue(expThresholdParam->get());

    expRatio = 1.0f;
    expRatioSmoother.setCurrentAndTargetValue(expRatioParam->get());

    attackTime = 10.0f;
    attackTimeSmoother.setCurrentAndTargetValue(attackTimeParam->get());

    releaseTime = 40.0f;
    releaseTimeSmoother.setCurrentAndTargetValue(releaseTimeParam->get());
     

}

void Parameters::update() noexcept
{
    gainSmoother.setTargetValue(juce::Decibels::decibelsToGain(gainParam->get()));

    compThresholdSmoother.setTargetValue(compThresholdParam->get());
    
    compRatioSmoother.setTargetValue(compRatioParam->get());
    expThresholdSmoother.setTargetValue(expThresholdParam->get());
    expRatioSmoother.setTargetValue(expRatioParam->get());
    attackTimeSmoother.setTargetValue(attackTimeParam->get());
    releaseTimeSmoother.setTargetValue(releaseTimeParam->get());
    
}

void Parameters::smoothen() noexcept
{
    gain = gainSmoother.getNextValue();
    
    compThreshold = compThresholdSmoother.getNextValue();
    
    
    compRatio = compRatioSmoother.getNextValue();
    expThreshold = expThresholdSmoother.getNextValue();
    expRatio = expRatioSmoother.getNextValue();
    attackTime = attackTimeSmoother.getNextValue();
    releaseTime = releaseTimeSmoother.getNextValue();
    
}
