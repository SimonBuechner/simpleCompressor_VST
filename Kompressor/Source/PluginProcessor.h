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
    
    
    float xrms_L = 0;
    float xrms_R = 0;


private:
    
    /*
    // Constants for compression/expansion
        static constexpr float CT = -25.0f;  // Threshold for compression
        static constexpr float CS = 0.5f;    // Compression ratio
        static constexpr float ET = -35.0f;  // Threshold for expansion
        static constexpr float ES = -2.0f;    // Expansion ratio
    */
    
    juce::AudioProcessorValueTreeState apvts {
            *this, nullptr, "Parameters", Parameters::createParameterLayout()
        };

    Parameters params;
    
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KompressorAudioProcessor)
};
