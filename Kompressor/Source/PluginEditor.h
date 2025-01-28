/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Parameters.h"
#include "RotaryKnob.h"
#include "LevelMeter.h"
#include "gainMeter.h"
#include "LookAndFeel.h"
#include "DoubleLevelMeter.h"

//==============================================================================
/**
*/
class KompressorAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    KompressorAudioProcessorEditor (KompressorAudioProcessor&);
    ~KompressorAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    KompressorAudioProcessor& audioProcessor;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KompressorAudioProcessorEditor)
    
    RotaryKnob gainKnob { "Makeup Gain", audioProcessor.apvts, gainParamID, true };
    RotaryKnob ctKnob { "Threshold", audioProcessor.apvts, compThresholdID  };
    RotaryKnob crKnob { "Ratio", audioProcessor.apvts, compRatioID  };
    RotaryKnob etKnob { "Threshold", audioProcessor.apvts, expThresholdID  };
    RotaryKnob erKnob { "Ratio", audioProcessor.apvts, expRatioID  };
    RotaryKnob atKnob { "Attack Time", audioProcessor.apvts, attackTimeID };
    RotaryKnob rtKnob { "Release Time", audioProcessor.apvts, releaseTimeID };
    
    juce::GroupComponent inputGroup, CompressorGroup, ExpanderGroup, timeGroup, gainGroup, outputGroup;
    
    DoubleLevelMeter inputmeter;
    DoubleLevelMeter outputmeter;
    gainMeter gainmeter;
    
    
    MainLookAndFeel mainLF;
    
 
};
