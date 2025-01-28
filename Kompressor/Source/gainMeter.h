/*
  ==============================================================================

    gainMeter.h
    Created: 21 Dec 2024 7:20:29pm
    Author:  Lina & Simon

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "LookAndFeel.h"


//==============================================================================
/*
*/
class gainMeter  : public juce::Component, private juce::Timer
{
public:
    gainMeter(std::atomic<float>& measurementL, std::atomic<float>& measurementR);
    ~gainMeter() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void drawLevel(juce::Graphics& g, float level, int x, int width);
    
    float maxPos = 0.0f;
    float minPos = 0.0f;

    static constexpr float maxdB = 0.0f;
    static constexpr float mindB = -90.0f;
    static constexpr float stepdB = 6.0f;
    
    int positionForLevel(float dbLevel) const noexcept
    {
        return int(std::round(juce::jmap(dbLevel, maxdB, mindB, maxPos, minPos)));
    }
    
    static constexpr float clampdB = 0.0f; //-120.0f;
    static constexpr float clampLevel = 1.0f; //0.000001f; // -120 dB
    
    float dbLevelL;
    float dbLevelR;

    std::atomic<float>& measurementL;
    std::atomic<float>& measurementR;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (gainMeter)
 
    
};
