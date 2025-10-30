/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class NeuralDistortionv1Editor  : public juce::AudioProcessorEditor
{
public:
    NeuralDistortionv1Editor (NeuralDistortionv1Processor&);
    ~NeuralDistortionv1Editor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;


private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    NeuralDistortionv1Processor& audioProcessor;
    juce::Slider distAmount;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NeuralDistortionv1Editor)
};
