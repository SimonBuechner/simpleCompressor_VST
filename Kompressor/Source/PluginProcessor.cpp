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
void KompressorAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    //params.sampleRate = sampleRate;
    params.prepareToPlay(sampleRate);
    params.reset();
    
    //tav = (1/sampleRate)/(1/sampleRate+params.T_tav);
    
    tav = 1-exp(-2.2*(1/sampleRate)/params.T_tav);

    
    levelinL.store(0.0f);
    levelinR.store(0.0f);
    
    leveloutL.store(0.0f);
    leveloutR.store(0.0f);
   
    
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
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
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

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    params.update();
    
    sampleRate = getSampleRate();

    attackTimeCoeff = 1-exp(-2.2/(sampleRate*(params.attackTime/1000)));
    releaseTimeCoeff = 1-exp(-2.2/(sampleRate*(params.releaseTime/1000)));
    

    float* channelDataL = buffer.getWritePointer(0);
    float* channelDataR = buffer.getWritePointer(1);
    
    //calculate Slope from Ratio, local
    float compSlope = 1-1/params.compRatio;
    float expSlope = 1-1/params.expRatio;
    
    float maxL_before = 0.0f;
    float maxR_before = 0.0f;
    
    float maxRMS_L = 0.0f;
    float maxRMS_R = 0.0f;
    
    float gainL = 0.0f;
    float gainR = 0.0f;
    
    float maxL_after = 0.0f;
    float maxR_after = 0.0f;
    

    // iterate through samples
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
        params.smoothen();
        
        float inL = channelDataL[sample];
        float inR = channelDataL[sample];
        
        maxL_before = std::max(maxL_before, std::abs(inL));
        maxR_before = std::max(maxR_before, std::abs(inR));
        
        // Rekursive Glättung für L und R
        xrms_L = (1 - tav) * xrms_L + tav * channelDataL[sample] * channelDataL[sample];
        xrms_R = (1 - tav) * xrms_R + tav * channelDataR[sample] * channelDataR[sample];

//        // Berechnung der Pegel für L und R
//        float X_L = juce::Decibels::gainToDecibels(xrms_L);
//        float X_R = juce::Decibels::gainToDecibels(xrms_R);
        
        maxRMS_L = std::max(maxRMS_L, std::abs(xrms_L));
        maxRMS_R = std::max(maxRMS_R, std::abs(xrms_R));
        
        // Quadratwurzel der RMS-Werte berechnen, damit wir decibelToGain verwenden können
        float amplitude_L = std::sqrt(xrms_L);
        float amplitude_R = std::sqrt(xrms_R);

        // Berechnung der Pegel
        float X_L = juce::Decibels::gainToDecibels(amplitude_L);
        float X_R = juce::Decibels::gainToDecibels(amplitude_R);
        
        

        // Gain-Berechnung für L
        float G_L = std::min({0.0f, compSlope * (params.compThreshold - X_L), expSlope * (params.expThreshold - X_L)});
        float G_L_lin = juce::Decibels::decibelsToGain(G_L);
        // Gain-Berechnung für R
        float G_R = std::min({0.0f, compSlope * (params.compThreshold - X_R), expSlope * (params.expThreshold - X_R)});
        float G_R_lin = juce::Decibels::decibelsToGain(G_R);

        // Attack und Release für L
        float coeff_L = (G_L_lin < params.g_L) ? attackTimeCoeff : releaseTimeCoeff;
        params.g_L = (1 - coeff_L) * params.g_L + coeff_L * G_L_lin;
        // Attack und Release für R
        float coeff_R = (G_R_lin < params.g_R) ? attackTimeCoeff : releaseTimeCoeff;
        params.g_R = (1 - coeff_R) * params.g_R + coeff_R * G_R_lin;
        
        gainL = std::max(gainL, std::abs(params.g_L));
        gainR = std::max(gainR, std::abs(params.g_R));

        // Anwendung der Comp Gain-Werte
        channelDataL[sample] *= params.g_L;
        channelDataR[sample] *= params.g_R;
        
        // Apply Makeup Gain
        float outL = channelDataL[sample] * params.gain;
        float outR = channelDataR[sample] * params.gain;
        
        channelDataL[sample] = outL;
        channelDataR[sample] = outR;
        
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
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    
    
    
    
    
    
    // Hier parameter festschreiben für projektspeichern
}

void KompressorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml.get() != nullptr && xml->hasTagName(apvts.state.getType())) {
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KompressorAudioProcessor();
}
