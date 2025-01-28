/*
  ==============================================================================

    DoubleLevelMeter.h
    Created: 23 Jan 2025 9:25:12pm
    Author:  Lina & Simon

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class DoubleLevelMeter : public juce::Component, private juce::Timer
{
public:
    DoubleLevelMeter(std::atomic<float>& PeakL, std::atomic<float>& PeakR, std::atomic<float>& RMSL, std::atomic<float>& RMSR);
    ~DoubleLevelMeter() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    
private:
    void timerCallback() override;
    void drawLevel(juce::Graphics& g, float peaklevel, float rmslevel, int x, int width);
    
    float maxPos = 0.0f;
    float minPos = 0.0f;

    static constexpr float maxdB = 6.0f;
    static constexpr float mindB = -60.0f;
    static constexpr float stepdB = 6.0f;
    
    int positionForLevel(float dbLevel) const noexcept
    {
        return int(std::round(juce::jmap(dbLevel, maxdB, mindB, maxPos, minPos)));
    }
    
    int positionForLevelrms(float dbLevelrms) const noexcept
    {
        return int(std::round(juce::jmap(dbLevelrms, maxdB, mindB, maxPos, minPos)));
    }
    
    static constexpr float clampdB = -120.0f;
    static constexpr float clampLevel = 0.000001f; // -120 dB
    
    float dbLevelL;
    float dbLevelR;
    float dbLevelrmsL;
    float dbLevelrmsR;
    float opacity;


    std::atomic<float>& PeakL;
    std::atomic<float>& PeakR;
    std::atomic<float>& RMSL;
    std::atomic<float>& RMSR;

    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DoubleLevelMeter)
};
