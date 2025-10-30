cmake_minimum_required(VERSION 3.15)
project(CondNeuralDistortion VERSION 0.0.1) 

add_subdirectory(../../../JUCE ./JUCE) # change to your JUCE path
add_subdirectory(../../../RTNeural/RTNeural ./RTNeural) # change to your RTNeural path


juce_add_plugin(CondNeuralDistortion
	COMPANY_NAME MialeAlex
	IS_SYNTH FALSE
	NEEDS_MIDI_INPUT FALSE
	IS_MIDI_EFFECT FALSE
	NEEDS_MIDI_OUTPUT FALSE
	COPY_PLUGIN_AFTER_BUILD FALSE
	PLUGIN_MANUFACTURER_CODE TRUE 
	PLUGIN_CODE Abc7 # should change for each plugin
	FORMATS AU VST3
	# should change for each plugin
	PRODUCT_NAME "CondNeuralDistortion")

juce_generate_juce_header(CondNeuralDistortion)

target_sources(CondNeuralDistortion
	PRIVATE 
	Source/PluginEditor.cpp 
	Source/PluginProcessor.cpp
	Source/RTNeuralLSTM.cpp)

target_compile_definitions(CondNeuralDistortion
	PUBLIC 
		JUCE_ALSA=1
		JUCE_DIRECTSOUND=1
		JUCE_DISABLE_CAUTIOUS_PARAMETER_ID_CHECKING=1
		JUCE_USE_OGGVORBIS=1
		JUCE_WEB_BROWSER=0
		JUCE_USE_CURL=0
		JUCE_VST3_CAN_REPLACE_VST2=0)

target_include_directories(CondNeuralDistortion PRIVATE ../RTNeural/RTNeural)


target_link_libraries(CondNeuralDistortion
	PRIVATE
		juce::juce_audio_utils
	PUBLIC
		juce::juce_recommended_config_flags
		juce::juce_recommended_lto_flags
		juce::juce_recommended_warning_flags
		RTNeural)