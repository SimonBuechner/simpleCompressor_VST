/*
  ==============================================================================

    LevelMeter.h
    Created: 16 Dec 2024 2:45:29pm
    Author:  Lina

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class LevelMeter : public juce::Component, private juce::Timer
{
public:
    LevelMeter(std::atomic<float>& measurementL, std::atomic<float>& measurementR);
    ~LevelMeter() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    
private:
    void timerCallback() override;
    
    float maxPos = 0.0f;
    float minPos = 0.0f;

    
    static constexpr float maxdB = 6.0f;
    static constexpr float mindB = -60.0f;
    static constexpr float stepdB = 6.0f;
    
    int positionForLevel(float dbLevel) const noexcept
    {
        return int(std::round(juce::jmap(dbLevel, maxdB, mindB, maxPos, minPos)));
    }


    std::atomic<float>& measurementL; std::atomic<float>& measurementR;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LevelMeter)
};
