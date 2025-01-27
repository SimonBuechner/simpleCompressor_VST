/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
KompressorAudioProcessorEditor::KompressorAudioProcessorEditor (KompressorAudioProcessor& p)
: AudioProcessorEditor (&p), audioProcessor (p), inputmeter(p.levelinL,p.levelinR,p.LevelrmsL,p.LevelrmsR), outputmeter(p.leveloutL, p.leveloutR, p.LeveloutrmsL, p.LeveloutrmsR), gainmeter(p.compgainL,p.compgainR)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setLookAndFeel(&mainLF);
    
    inputGroup.setText("Input");
    inputGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    inputGroup.addAndMakeVisible(inputmeter);
    addAndMakeVisible(inputGroup);
    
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
    
    timeGroup.setText("Envelope");
    timeGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    timeGroup.addAndMakeVisible(atKnob);
    timeGroup.addAndMakeVisible(rtKnob);
    addAndMakeVisible(timeGroup);
    
    gainGroup.setText("Red.");
    gainGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    gainGroup.addAndMakeVisible(gainmeter);
    addAndMakeVisible(gainGroup);
    
    outputGroup.setText("Output");
    outputGroup.setTextLabelPosition(juce::Justification::horizontallyCentred);
    outputGroup.addAndMakeVisible(gainKnob);
    outputGroup.addAndMakeVisible(outputmeter);
    addAndMakeVisible(outputGroup);
  
    setSize(640, 330);
}

KompressorAudioProcessorEditor::~KompressorAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

//==============================================================================
void KompressorAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(Colors::background);

    
    //auto image = juce::ImageCache::getFromMemory( BinaryData::Logo_png, BinaryData::Logo_pngSize); int destWidth = image.getWidth() / 2; int destHeight = image.getHeight() / 2; g.drawImage(image, getWidth() / 2 - destWidth / 2, 0, destWidth, destHeight, 0, 0, image.getWidth(), image.getHeight());
}

void KompressorAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
   
    auto bounds = getLocalBounds();
    int y = 10;
    int height = bounds.getHeight() - 20; // Position the groups
    inputGroup.setBounds(10, y, 60, height);
    CompressorGroup.setBounds(80, y, 190, height/2);
    ExpanderGroup.setBounds(80, y + height/2, 190, height/2);
    gainGroup.setBounds(410, y, 60 , height);
    outputGroup.setBounds(bounds.getWidth() - 160, y, 150, height);
    timeGroup.setBounds(CompressorGroup.getRight() + 10, y, gainGroup.getX() - CompressorGroup.getRight() - 20, height);
    // Position the knobs inside the groups
    ctKnob.setTopLeftPosition(15, 30);
    crKnob.setTopLeftPosition(105, 30);
    etKnob.setTopLeftPosition(15, 30);
    erKnob.setTopLeftPosition(105, 30);
    atKnob.setTopLeftPosition(25, 30);
    rtKnob.setTopLeftPosition(25, height/2 +30);
    gainKnob.setTopLeftPosition(20, 30);
    
    inputmeter.setBounds(15, 30, 30, height - 50 );
    gainmeter.setBounds(15, 30, 30, height - 50 );
    outputmeter.setBounds(outputGroup.getWidth() - 45, 30, 30, height - 50 );
    
}
