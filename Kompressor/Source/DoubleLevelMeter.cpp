/*
  ==============================================================================

    DoubleLevelMeter.cpp
    Created: 23 Jan 2025 9:25:12pm
    Author:  Lina & Simon

  ==============================================================================
*/

#include <JuceHeader.h>
#include "DoubleLevelMeter.h"
#include "LookAndFeel.h"


//==============================================================================
DoubleLevelMeter::DoubleLevelMeter(std::atomic<float>& PeakL_, std::atomic<float>& PeakR_, std::atomic<float>& RMSL_, std::atomic<float>& RMSR_)
: dbLevelL(clampdB), dbLevelR(clampdB), PeakL(PeakL_), PeakR(PeakR_), RMSL(RMSL_),RMSR(RMSR_)
{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.
    setOpaque(true);
    startTimerHz(60);
}

DoubleLevelMeter::~DoubleLevelMeter()
{
}

void DoubleLevelMeter::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */
    const auto bounds = getLocalBounds();

    g.fillAll(Colors::LevelMeter::background);   // clear the background

    g.setFont (Fonts::getFont(10.0f));
    for (float db = maxdB; db >= mindB; db -= stepdB)
    {
        int y = positionForLevel(db);
        g.setColour(Colors::LevelMeter::tickLine);
        g.fillRect(0, y, 16, 1);
        g.setColour(Colors::LevelMeter::tickLabel);
        g.drawSingleLineText(juce::String(int(db)), bounds.getWidth(), y + 3, juce::Justification::right);
    }

    
    drawLevel(g, dbLevelL, dbLevelrmsL, 0, 7);
    drawLevel(g, dbLevelR, dbLevelrmsR, 9, 7);
}

void DoubleLevelMeter::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
    maxPos = 4.0f;
    minPos = float(getHeight()) - 4.0f;
}

void DoubleLevelMeter::timerCallback() {
    
    dbLevelL = juce::Decibels::gainToDecibels(PeakL.load(), clampdB);
    dbLevelR = juce::Decibels::gainToDecibels(PeakL.load(), clampdB);
    
    // claculate RMS Level for energy-value (rms)
    dbLevelrmsL = 10.0f * std::log10(std::max(RMSL.load(), clampdB));
    dbLevelrmsR = 10.0f * std::log10(std::max(RMSR.load(), clampdB));
    
    repaint();
    
}

void DoubleLevelMeter::drawLevel(juce::Graphics& g, float peaklevel, float rmslevel, int x, int width)
{
    int peakY = positionForLevel(peaklevel);
    if (peaklevel > 0.0f)
    {
        int y0 = positionForLevel(0.0f);
        g.setColour(Colors::LevelMeter::tooLoud.withAlpha(0.6f));
        g.fillRect(x, peakY, width, y0 - peakY);
        g.setColour(Colors::LevelMeter::levelOK.withAlpha(0.8f));
        g.fillRect(x, y0, width, getHeight() - y0);
    } else if (peakY < getHeight())
    {
        g.setColour(Colors::LevelMeter::levelOK.withAlpha(0.8f));
        g.fillRect(x, peakY, width, getHeight() - peakY);
    }
    int rmsY = positionForLevel(rmslevel);
    if (rmslevel > 0.0f)
    {
        int y0 = positionForLevel(0.0f);
        g.setColour(Colors::LevelMeter::tooLoud.withAlpha(1.0f));
        g.fillRect(x, rmsY, width, y0 - rmsY);
        g.setColour(Colors::LevelMeter::levelOK.withAlpha(1.0f));
        g.fillRect(x, y0, width, getHeight() - y0);
    } else if (rmsY < getHeight())
    {
        g.setColour(Colors::LevelMeter::RMS.withAlpha(1.0f));
        g.fillRect(x, rmsY, width, getHeight() - rmsY);
    }
}
