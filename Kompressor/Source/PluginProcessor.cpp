/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "ProtectYourEars.h"

//==============================================================================
KompressorAudioProcessor::KompressorAudioProcessor() :
    AudioProcessor(
                   BusesProperties()
                   .withInput("Input", juce::AudioChannelSet::stereo(), true)
                   .withOutput("Output", juce::AudioChannelSet::stereo(), true)
),
    params(apvts)
{
}

KompressorAudioProcessor::~KompressorAudioProcessor()
{
}

//==============================================================================
const juce::String KompressorAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool KompressorAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool KompressorAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool KompressorAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double KompressorAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int KompressorAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int KompressorAudioProcessor::getCurrentProgram()
{
    return 0;
}

void KompressorAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String KompressorAudioProcessor::getProgramName (int index)
{
    return {};
}

void KompressorAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void KompressorAudioProcessor::prepareToPlay (double NewsampleRate, int samplesPerBlock)
{
    // Schattenwirkung verhindern
    sampleRate = NewsampleRate;
    
    params.prepareToPlay(sampleRate);
    params.reset();
    
    //float T_tav2 = 0.01;
    
    tav = 1.0 - exp(-2.2 * (1.0 / sampleRate) / params.T_tav);

    
    levelinL.store(0.0f);
    levelinR.store(0.0f);
    
    leveloutL.store(0.0f);
    leveloutR.store(0.0f);
    
    g_L = 1;
    g_R = 1;
   
    
}

void KompressorAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool KompressorAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void KompressorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, [[maybe_unused]] juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();


    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    params.update();
    
    sampleRate = getSampleRate();

    attackTimeCoeff = 1-exp(-2.2/(sampleRate*(params.attackTime/1000)));
    releaseTimeCoeff = 1-exp(-2.2/(sampleRate*(params.releaseTime/1000)));

    

    float* channelDataL = buffer.getWritePointer(0);
    float* channelDataR = buffer.getWritePointer(1);
    
    //calculate Slope from Ratio, local
    double compSlope = 1-1/params.compRatio;
    double expSlope = 1-1/params.expRatio;
    
    double maxL_before = 0.0;
    double maxR_before = 0.0;
    
    double maxRMS_L = 0.0f;
    double maxRMS_R = 0.0f;
    
    double gainL = 0.0;
    double gainR = 0.0;
    
    float maxL_after = 0.0f;
    float maxR_after = 0.0f;
    
    float out_xrms_L = 0.0f;
    float out_xrms_R = 0.0f;
    

    // iterate through samples
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        params.smoothen();
        
        double inL = channelDataL[sample];
        double inR = channelDataR[sample];
        
        maxL_before = std::max(maxL_before, std::abs(inL));
        maxR_before = std::max(maxR_before, std::abs(inR));
        
        // Rekursive Glättung für L und R
        xrms_L = (1 - tav) * xrms_L + tav * (inL*inL);
        xrms_R = (1 - tav) * xrms_R + tav * (inR*inR);

        
        maxRMS_L = std::max(maxRMS_L, std::abs(xrms_L));
        maxRMS_R = std::max(maxRMS_R, std::abs(xrms_R));
        
        // Quadratwurzel der RMS-Werte berechnen, damit wir decibelToGain verwenden können
        double amplitude_L = std::sqrt(xrms_L);
        double amplitude_R = std::sqrt(xrms_R);

        // Berechnung der Pegel
        double X_L = juce::Decibels::gainToDecibels(amplitude_L);
        double X_R = juce::Decibels::gainToDecibels(amplitude_R);
        
        

        // Gain-Berechnung für L
        double G_L = std::min({0.0, compSlope * (params.compThreshold - X_L), expSlope * (params.expThreshold - X_L)});
        G_L = std::max(G_L, -160.0); //limit expander reduction to 160dB
        double G_L_lin = juce::Decibels::decibelsToGain(G_L);
        // Gain-Berechnung für R
        double G_R = std::min({0.0, compSlope * (params.compThreshold - X_R), expSlope * (params.expThreshold - X_R)});
        G_R = std::max(G_R, -160.0); // limit expander redcution to 160dB
        double G_R_lin = juce::Decibels::decibelsToGain(G_R);

        
        // Attack und Release für L
        double coeff_L;
        if (G_L_lin < g_L) {
            coeff_L = attackTimeCoeff;
        } else {
            coeff_L = releaseTimeCoeff;
        }
        g_L = (1 - coeff_L) * g_L + coeff_L * G_L_lin;
        
        
        // Attack und Release für R
        double coeff_R;
        if (G_R_lin < g_R) {
            coeff_R = attackTimeCoeff;
        } else {
            coeff_R = releaseTimeCoeff;
        }
        g_R = (1 - coeff_R) * g_R + coeff_R * G_R_lin;
        
        gainL = std::max(gainL, std::abs(g_L));
        gainR = std::max(gainR, std::abs(g_R));

        // Anwendung der Comp Gain-Werte
        channelDataL[sample] *= g_L;
        channelDataR[sample] *= g_R;
        
        
        // Apply Makeup Gain
        float outL = channelDataL[sample] * params.gain;
        float outR = channelDataR[sample] * params.gain;
      
        channelDataL[sample] = outL;
        channelDataR[sample] = outR;
        
        // Rekursive Glättung für L und R
        out_xrms_L = (1 - tav) * out_xrms_L + tav * (outL*outL);
        out_xrms_R = (1 - tav) * out_xrms_R + tav * (outR*outR);

        
        maxL_after = std::max(maxL_after, std::abs(outL));
        maxR_after = std::max(maxR_after, std::abs(outR));
    }
    
    
    #if JUCE_DEBUG
    protectYourEars(buffer);
    #endif
    
    LevelrmsL.store(maxRMS_L);
    LevelrmsR.store(maxRMS_R);
    
    levelinL.store(maxL_before);
    levelinR.store(maxR_before);
    
    compgainL.store(gainL);
    compgainR.store(gainR);
    
    LeveloutrmsL.store(out_xrms_L);
    LeveloutrmsR.store(out_xrms_R);
    
    leveloutL.store(maxL_after);
    leveloutR.store(maxR_after);

}

//==============================================================================
bool KompressorAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* KompressorAudioProcessor::createEditor()
{
    return new KompressorAudioProcessorEditor (*this);
}

//==============================================================================
void KompressorAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    copyXmlToBinary(*apvts.copyState().createXml(), destData);
    
}

void KompressorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml.get() != nullptr && xml->hasTagName(apvts.state.getType())) {
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }

}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KompressorAudioProcessor();
}
