/*
  ==============================================================================

    LevelMeter.cpp
    Created: 16 Dec 2024 2:45:29pm
    Author:  Lina

  ==============================================================================
*/

#include <JuceHeader.h>
#include "LevelMeter.h"

//==============================================================================
LevelMeter::LevelMeter(std::atomic<float>& measurementL_, std::atomic<float>& measurementR_)
    : measurementL(measurementL_), measurementR(measurementR_), dbLevelL(clampdB), dbLevelR(clampdB)
{
    setOpaque(true);
    startTimerHz(60);
}

LevelMeter::~LevelMeter()
{
}

void LevelMeter::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */
    const auto bounds = getLocalBounds();

    g.fillAll(juce::Colours::darkgrey);   // clear the background

    g.setFont (juce::FontOptions (8.0f));
    for (float db = maxdB; db >= mindB; db -= stepdB)
    {
        int y = positionForLevel(db);
        g.setColour(juce::Colours::grey);
        g.fillRect(0, y, 16, 1);
        g.setColour(juce::Colours::white);
        g.drawSingleLineText(juce::String(int(db)), bounds.getWidth(), y + 3,
                             juce::Justification::right);
    }

    
    drawLevel(g, dbLevelL, 0, 7);
    drawLevel(g, dbLevelR, 9, 7);

}

void LevelMeter::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
    maxPos = 4.0f;
    minPos = float(getHeight()) - 4.0f;
}

void LevelMeter::timerCallback() {
    
    dbLevelL = juce::Decibels::gainToDecibels(measurementL.load(), clampdB);
    dbLevelR = juce::Decibels::gainToDecibels(measurementR.load(), clampdB);
    
    repaint();
    
}


void LevelMeter::drawLevel(juce::Graphics& g, float level, int x, int width)
{
    int y = positionForLevel(level);
    if (level > 0.0f)
    {
        int y0 = positionForLevel(0.0f);
        g.setColour(juce::Colours::red);
        g.fillRect(x, y, width, y0 - y);
        g.setColour(juce::Colours::green);
        g.fillRect(x, y0, width, getHeight() - y0);
    } else if (y < getHeight())
    {
        g.setColour(juce::Colours::green);
        g.fillRect(x, y, width, getHeight() - y);
    }
}
