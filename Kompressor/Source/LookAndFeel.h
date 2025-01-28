/*
  ==============================================================================

    LookAndFell.h
    Created: 21 Jan 2025 1:37:28pm
    Author:  Simon Buechner

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>


namespace Colors
{
    const juce::Colour background { 240, 220, 235 };
    const juce::Colour header { 40, 40, 40 };

    namespace Knob
    {
        const juce::Colour trackBackground { 205, 200, 195 };
        const juce::Colour trackActive { 177, 101, 135 };
        const juce::Colour outline { 255, 250, 245 };
        const juce::Colour gradientTop { 250, 245, 240 };
        const juce::Colour gradientBottom { 240, 235, 230 };
        const juce::Colour dial { 100, 100, 100 };
        const juce::Colour dropShadow { 195, 190, 185 };
        const juce::Colour label { 80, 80, 80 };
        const juce::Colour textBoxBackground { 80, 80, 80 };
        const juce::Colour value { 240, 240, 240 };
        const juce::Colour caret { 255, 255, 255 };
    }

    namespace Group
    {
        const juce::Colour label { 90, 90, 90 };
        const juce::Colour outline { 255, 235, 250 };
    }

    namespace Button
    {
        const juce::Colour text { 80, 80, 80 };
        const juce::Colour textToggled { 40, 40, 40 };
        const juce::Colour background { 245, 240, 235 };
        const juce::Colour backgroundToggled { 255, 250, 245 };
        const juce::Colour outline { 235, 230, 225 };
    }

    namespace LevelMeter
    {
        const juce::Colour background { 245, 220, 235 };
        const juce::Colour tickLine { 200, 200, 200 };
        const juce::Colour tickLabel { 80, 80, 80 };
        const juce::Colour tooLoud { 226, 74, 81 };
        const juce::Colour levelOK { 224, 157, 187 };
        const juce::Colour RMS { 177, 101, 135 }; // same colour as knob traces
    }
    namespace GainMeter
    {
        const juce::Colour background { 245, 220, 235 };
        const juce::Colour tickLine { 200, 200, 200 };
        const juce::Colour tickLabel { 80, 80, 80 };
        //const juce::Colour tooLoud { 226, 74, 81 };
        const juce::Colour levelOK { 65, 58, 206 };
    }
}


class RotaryKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    RotaryKnobLookAndFeel();
    
    juce::Font getLabelFont(juce::Label&) override;

    static RotaryKnobLookAndFeel* get()
    {
        static RotaryKnobLookAndFeel instance;
        return &instance;
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override;
    
    
    
//    juce::Label* createSliderTextBox(juce::Slider&) override;
//
//    void drawTextEditorOutline(juce::Graphics&, int, int, juce::TextEditor&) override { }
//    void fillTextEditorBackground(juce::Graphics&, int width, int height, juce::TextEditor&) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RotaryKnobLookAndFeel)

    juce::DropShadow dropShadow { Colors::Knob::dropShadow, 6, { 0, 3 } };
};




class Fonts
{
    Fonts() = delete;
public:
    static juce::Font getFont(float height = 16.0f);
private:
    static const juce::Typeface::Ptr typeface;
};




class MainLookAndFeel : public juce::LookAndFeel_V4 {
    public:
        MainLookAndFeel();
        juce::Font getLabelFont(juce::Label&) override;
    private: JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainLookAndFeel)
};
