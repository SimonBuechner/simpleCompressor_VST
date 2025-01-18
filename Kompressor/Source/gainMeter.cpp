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
gainMeter::gainMeter(std::atomic<float>& measurementL_, std::atomic<float>& measurementR_)  : measurementL(measurementL_), measurementR(measurementR_), dbLevelL(clampdB), dbLevelR(clampdB)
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
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */
    
    const auto bounds = getLocalBounds();

    g.fillAll(juce::Colours::black);   // clear the background

    g.setFont (juce::FontOptions (8.0f));
    for (float db = maxdB; db >= mindB; db -= stepdB)
    {
        int y = positionForLevel(db);
        g.setColour(juce::Colours::grey);
        g.fillRect(0, y, 30, 1);
        g.setColour(juce::Colours::white);
       // g.drawSingleLineText(juce::String(int(db)), bounds.getWidth(), y + 3,
                           //  juce::Justification::right);
    }

    
    drawLevel(g, dbLevelL, 3, 10);
    drawLevel(g, dbLevelR, 17, 10);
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
    DBG("gainMeter: " << level);

    int y0 = 0; //positionForLevel(0.0f);
    g.setColour(juce::Colours::white);
    g.fillRect(x, y0 , width, y-y0);
    

}
