/*
  ==============================================================================

    gainMeter.cpp
    Created: 21 Dec 2024 7:20:29pm
    Author:  Lina

  ==============================================================================
*/

#include <JuceHeader.h>
#include "gainMeter.h"

//==============================================================================
gainMeter::gainMeter(std::atomic<float>& measurementL_, std::atomic<float>& measurementR_)
    : dbLevelL(clampdB), dbLevelR(clampdB), measurementL(measurementL_), measurementR(measurementR_)
{
    // In your constructor, you should add any child components, and
    // initialise any special settings that your component needs.
    setOpaque(true);
    startTimerHz(60);

}

gainMeter::~gainMeter()
{
}

void gainMeter::paint (juce::Graphics& g)
{

    const auto bounds = getLocalBounds();

    g.fillAll(Colors::GainMeter::background);
    g.setFont(Fonts::getFont(10.0f));

    for (float db = maxdB; db >= mindB; db -= stepdB) {
        int y = positionForLevel(db);
        g.setColour(Colors::GainMeter::tickLine);
        g.fillRect(0, y, 16, 1);
        g.setColour(Colors::GainMeter::tickLabel);
        g.drawSingleLineText(juce::String(int(db)), bounds.getWidth(), y + 3, juce::Justification::right);
    }

    
    drawLevel(g, dbLevelL, 0, 7);
    drawLevel(g, dbLevelR, 9, 7);
}

void gainMeter::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
    maxPos = 4.0f;
    minPos = float(getHeight()) - 4.0f;
}

void gainMeter::timerCallback() {
    dbLevelL = juce::Decibels::gainToDecibels(measurementL.load());
    dbLevelR = juce::Decibels::gainToDecibels(measurementR.load());
    
    repaint();
    
}

void gainMeter::drawLevel(juce::Graphics& g, float level, int x, int width)
{
    int y = positionForLevel(level);
    //DBG("gainMeter: " << level);

    int y0 = 0; //positionForLevel(0.0f);
    g.setColour(juce::Colours::white);
    g.fillRect(x, y0 , width, y-y0);
    

}
