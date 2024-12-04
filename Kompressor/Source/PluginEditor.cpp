/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
KompressorAudioProcessorEditor::KompressorAudioProcessorEditor (KompressorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    CompressorGroup.setText("Compressor");
    CompressorGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    CompressorGroup.addAndMakeVisible(ctKnob);
    CompressorGroup.addAndMakeVisible(crKnob);
    addAndMakeVisible(CompressorGroup);
    
    ExpanderGroup.setText("Expander");
    ExpanderGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    ExpanderGroup.addAndMakeVisible(etKnob);
    ExpanderGroup.addAndMakeVisible(erKnob);
    addAndMakeVisible(ExpanderGroup);
    
    timeGroup.setText("Attack & Release");
    timeGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    timeGroup.addAndMakeVisible(atKnob);
    timeGroup.addAndMakeVisible(rtKnob);
    addAndMakeVisible(timeGroup);
    
    outputGroup.setText("Output");
    outputGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    outputGroup.addAndMakeVisible(gainKnob);
    addAndMakeVisible(outputGroup);
  
    
    setSize(500, 330);
}

KompressorAudioProcessorEditor::~KompressorAudioProcessorEditor()
{
}

//==============================================================================
void KompressorAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(juce::Colours::darkgrey);

}

void KompressorAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
   
    auto bounds = getLocalBounds();
    int y = 10;
    int height = bounds.getHeight() - 20; // Position the groups
    CompressorGroup.setBounds(10, y, 190, height/2);
    ExpanderGroup.setBounds(10, y + height/2, 190, height/2);
    outputGroup.setBounds(bounds.getWidth() - 160, y, 150, height);
    timeGroup.setBounds(CompressorGroup.getRight() + 10, y,outputGroup.getX() - CompressorGroup.getRight() - 20, height);
    // Position the knobs inside the groups
    ctKnob.setTopLeftPosition(15, 30);
    crKnob.setTopLeftPosition(105, 30);
    etKnob.setTopLeftPosition(15, 30);
    erKnob.setTopLeftPosition(105, 30);
    atKnob.setTopLeftPosition(25, 30);
    rtKnob.setTopLeftPosition(25, height/2 +10);
    gainKnob.setTopLeftPosition(25, 30);
    
}
