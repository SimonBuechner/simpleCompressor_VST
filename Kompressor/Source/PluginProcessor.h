/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Parameters.h"

//==============================================================================
/**
*/
class KompressorAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    KompressorAudioProcessor();
    ~KompressorAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
    
    float xrms_L = 0.0f;
    float xrms_R = 0.0f;
    float out_xrms_L = 0.0f;
    float out_xrms_R = 0.0f;
    
    float g_L;
    float g_R;
    
    float tav;
    float attackTimeCoeff;
    float releaseTimeCoeff;
    float sampleRate;
    
    std::atomic<float> levelinL, levelinR, leveloutL, leveloutR, compgainL, compgainR, LevelrmsL, LevelrmsR, LeveloutrmsL, LeveloutrmsR;

    juce::AudioProcessorValueTreeState apvts {
            *this, nullptr, "Parameters", Parameters::createParameterLayout()
        };

private:

    Parameters params;
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KompressorAudioProcessor)
};
