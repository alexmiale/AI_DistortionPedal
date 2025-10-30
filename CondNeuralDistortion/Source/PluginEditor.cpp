/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
NeuralDistortionv1Editor::NeuralDistortionv1Editor (NeuralDistortionv1Processor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);

    distAmount.setSliderStyle(juce::Slider::LinearBarVertical);
    distAmount.setRange(0.0, 1.0, 0.0);
    distAmount.setTextBoxStyle(juce::Slider::NoTextBox, false, 90, 0);
    distAmount.setPopupDisplayEnabled(true, false, this);
    distAmount.setValue(0.0);
    addAndMakeVisible(&distAmount);

    distAmount.addListener(&audioProcessor);
    
}

NeuralDistortionv1Editor::~NeuralDistortionv1Editor()
{
}

//==============================================================================
void NeuralDistortionv1Editor::paint (juce::Graphics& g)
{
  
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (juce::Colours::white);

    g.setColour (juce::Colours::black);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Distortion test", getLocalBounds(), juce::Justification::centred, 1);
    
}

void NeuralDistortionv1Editor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    distAmount.setBounds(100, 10, 20, getHeight() - 60);
}