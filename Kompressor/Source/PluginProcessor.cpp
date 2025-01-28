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
void KompressorAudioProcessor::prepareToPlay (double HostSampleRate, int samplesPerBlock)
{
    // convert double smapleRate to float
    sampleRate = (float) HostSampleRate;
    
    params.prepareToPlay(sampleRate);
    params.reset();
    
    //float T_tav2 = 0.01;
    
    tav = 1.0f - exp(-2.2f * (1.0f / sampleRate) / params.T_tav);

    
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
    
    sampleRate = (float) getSampleRate();

    attackTimeCoeff = 1-exp(-2.2f/(sampleRate*(params.attackTime/1000.0f)));
    releaseTimeCoeff = 1-exp(-2.2f/(sampleRate*(params.releaseTime/1000.0f)));

    

    float* channelDataL = buffer.getWritePointer(0);
    float* channelDataR = buffer.getWritePointer(1);
    
    //calculate Slope from Ratio, local
    float compSlope = 1-1/params.compRatio;
    float expSlope = 1-1/params.expRatio;
    
    
    //Input Level Meter
    float maxL_before = 0.0;
    float maxR_before = 0.0;
    
    float maxRMS_L = 0.0f;
    float maxRMS_R = 0.0f;
    
    
    // Reduction Meter
    float gainL = 0.0;
    float gainR = 0.0;
    
    
    // Output Level Meter
    float maxL_after = 0.0f;
    float maxR_after = 0.0f;
    
    float maxOutRMS_L = 0.0f;
    float maxOutRMS_R = 0.0f;
    

    // iterate through samples
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        params.smoothen();
        
        float inL = channelDataL[sample];
        float inR = channelDataR[sample];
        
        
        // Input Level Meter
        maxL_before = std::max(maxL_before, std::abs(inL));
        maxR_before = std::max(maxR_before, std::abs(inR));
        
        
        
        // Rekursive Glättung für L und R --> Energiegröße
        xrms_L = (1 - tav) * xrms_L + tav * (inL*inL);
        xrms_R = (1 - tav) * xrms_R + tav * (inR*inR);
        


        maxRMS_L = std::max(maxRMS_L, std::abs(xrms_L));
        maxRMS_R = std::max(maxRMS_R, std::abs(xrms_R));
        
        

        // Berechnung der Pegel
        float X_L = 10.0f * std::log10(xrms_L);
        float X_R = 10.0f * std::log10(xrms_R);
        
        

        // Gain-Berechnung für L
        float G_L = std::min({0.0f, compSlope * (params.compThreshold - X_L), expSlope * (params.expThreshold - X_L)});
        G_L = std::max(G_L, -160.0f); //limit expander reduction to 160dB
        float G_L_lin  = std::pow(10.0f, G_L / 20.0f); // /20 um fehlende 2 auszugleichen
        
        
        // Gain-Berechnung für R
        float G_R = std::min({0.0f, compSlope * (params.compThreshold - X_R), expSlope * (params.expThreshold - X_R)});
        G_R = std::max(G_R, -160.0f); // limit expander redcution to 160dB
        float G_R_lin  = std::pow(10.0f, G_R / 20.0f); // /20 um fehlende 2 auszugleichen

        
        // Attack und Release für L
        float coeff_L;
        if (G_L_lin < g_L) {
            coeff_L = attackTimeCoeff;
        } else {
            coeff_L = releaseTimeCoeff;
        }
        g_L = (1 - coeff_L) * g_L + coeff_L * G_L_lin;
        
        
        // Attack und Release für R
        float coeff_R;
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
        
        
        // Output Level Meter
        maxL_after = std::max(maxL_after, std::abs(outL));
        maxR_after = std::max(maxR_after, std::abs(outR));
        
        // RMS über Rekursive Glättung (out) --> Energiegröße
        out_xrms_L = (1 - tav) * out_xrms_L + tav * (outL*outL);
        out_xrms_R = (1 - tav) * out_xrms_R + tav * (outR*outR);
        
        //DEBUG: Selbst diese Pegel werden niedriger angezeigt - auch wenn sie an der gleichen Stelle implementiert werden ...
//        out_xrms_L = (1 - tav) * out_xrms_L + tav * (inL * inL);
//        out_xrms_R = (1 - tav) * out_xrms_R + tav * (inR * inR);

        
        maxOutRMS_L = std::max(maxOutRMS_L, std::abs(out_xrms_L));
        maxOutRMS_R = std::max(maxOutRMS_R, std::abs(out_xrms_R));
        

    }
    
    
    #if JUCE_DEBUG
    protectYourEars(buffer);
    #endif
    
    // Input Level Meter
    LevelrmsL.store(maxRMS_L);
    LevelrmsR.store(maxRMS_R);
    
    levelinL.store(maxL_before);
    levelinR.store(maxR_before);
    
    
    // Reduction Meter
    compgainL.store(gainL);
    compgainR.store(gainR);
    
    
    // Output Level Meter
    LeveloutrmsL.store(maxOutRMS_L);
    LeveloutrmsR.store(maxOutRMS_R);
    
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
