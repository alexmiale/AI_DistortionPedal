/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


//==============================================================================
NeuralDistortionv1Processor::NeuralDistortionv1Processor()
     : AudioProcessor (BusesProperties()
                    .withInput  ("Input",  juce::AudioChannelSet::mono(), true)
                    .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                       )

{
    

} 

NeuralDistortionv1Processor::~NeuralDistortionv1Processor()
{
}

//==============================================================================
const juce::String NeuralDistortionv1Processor::getName() const
{
    return JucePlugin_Name;
}

bool NeuralDistortionv1Processor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool NeuralDistortionv1Processor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool NeuralDistortionv1Processor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double NeuralDistortionv1Processor::getTailLengthSeconds() const
{
    return 0.0;
}

int NeuralDistortionv1Processor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int NeuralDistortionv1Processor::getCurrentProgram()
{
    return 0;
}

void NeuralDistortionv1Processor::setCurrentProgram (int index)
{
}

const juce::String NeuralDistortionv1Processor::getProgramName (int index)
{
    return {};
}

void NeuralDistortionv1Processor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
using Vec2d = std::vector<std::vector<float>>;

// takes in 2D vector, swaps rows for columns and columns for rows
Vec2d transpose(const Vec2d& x)
{
    auto outer_size = x.size();
    auto inner_size = x[0].size();
    Vec2d y(inner_size, std::vector<float>(outer_size, 0.0f));

    for (size_t i = 0; i < outer_size; ++i)
    {
        for (size_t j = 0; j < inner_size; ++j)
            y[j][i] = x[i][j];
    }

    return y;
}

void NeuralDistortionv1Processor::prepareToPlay (double sampleRate, int samplesPerBlock) 
{
    modelFilePath = "C:/Users/miale.a/Documents/GitHub/AI_DistortionPedal/models/TS9_FullD.json";

    std::cout << "Loading model from path: " << modelFilePath << std::endl;
    std::ifstream jsonStream(modelFilePath, std::ifstream::binary);
    if (!jsonStream.is_open()) {
        std::cerr << "ERROR: Failed to open model file: " << modelFilePath << std::endl;
        std::cerr << "Current working directory might be different during build process" << std::endl;
        // Don't crash - the plugin can still be instantiated without the model
        return;
    }

    nlohmann::json fullJson;
    jsonStream >> fullJson;
                    
    auto& lstm = model.get<0>();
    auto& dense = model.get<1>();

    Vec2d lstm_weights_ih = fullJson["/state_dict/rec.weight_ih_l0"_json_pointer]; 
    lstm.setWVals(transpose(lstm_weights_ih));

    std::cout << "Loaded lstm input weights";

    Vec2d lstm_weights_hh = fullJson["/state_dict/rec.weight_hh_l0"_json_pointer];
    lstm.setUVals(transpose(lstm_weights_hh));

    std::cout << "Loaded lstm hidden weights";

    std::vector<float> lstm_bias_ih = fullJson["/state_dict/rec.bias_ih_l0"_json_pointer];
    std::vector<float> lstm_bias_hh = fullJson["/state_dict/rec.bias_hh_l0"_json_pointer];
    for (int i = 0; i < 80; ++i)
        lstm_bias_hh[i] += lstm_bias_ih[i];
    lstm.setBVals(lstm_bias_hh);

    std::cout << "Loaded lstm bias";

    Vec2d dense_weights = fullJson["/state_dict/lin.weight"_json_pointer];
    dense.setWeights(dense_weights);

    std::cout << "Loaded dense weights";

    std::vector<float> dense_bias = fullJson["/state_dict/lin.bias"_json_pointer];
    dense.setBias(dense_bias.data());

    std::cout << "Loaded dense bias";
    std::cout << "Model loaded successfully";
    
    model.reset();
    /*
    Differences from other file:
    nlohmann::json modelJson = fullJson["state_dict"]; gets split into:
    std::vector<float> lstm_bias_ih = fullJson["/state_dict/rec.bias_ih_l0"_json_pointer]; 
        has __json_pointer following every path
        does not used jsonFile.at(...), uses jsonFile[...]
        includes ["/state_dict/rec.bias"] instead of ["state_dict"].at(rec.bias...)
    
    I believe it sounds better but not fully correct
    */
}

void NeuralDistortionv1Processor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool NeuralDistortionv1Processor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void NeuralDistortionv1Processor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // juce::ScopedNoDenormals noDenormals;
    // auto totalNumInputChannels  = getTotalNumInputChannels();
    // auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    // for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
    //     buffer.clear (i, 0, buffer.getNumSamples());

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    auto* channelInputData = buffer.getReadPointer(channel);
    auto* channelOutputData = buffer.getWritePointer(channel);


    for (int sample = 0; sample < buffer.getNumSamples(); sample++)
    {
        const float *in = &channelInputData[sample];
        channelOutputData[sample] = model.forward(in) + *in;
    }

    // ..do something to the data...
    // add to other output channel
    for (int ch = 1; ch < buffer.getNumChannels(); ch++) {
        buffer.copyFrom(ch, 0, buffer, 0, 0, buffer.getNumSamples());
    }
}

//==============================================================================
bool NeuralDistortionv1Processor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* NeuralDistortionv1Processor::createEditor()
{
    return new NeuralDistortionv1Editor (*this);
}

//==============================================================================
void NeuralDistortionv1Processor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void NeuralDistortionv1Processor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NeuralDistortionv1Processor();
}
