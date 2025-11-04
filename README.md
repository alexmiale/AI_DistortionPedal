# AI_DistortionPedal

This project aims to develop novel machine learning (ML) solutions that run AI music models on hardware accelerators commonly found on modern chipsets, like graphics cards (GPUs), digital signal processors (DSPs), and tensor processing units. In particular, I will focus on AI-based audio plugins that are compatible with DAWs.

AI is increasingly prominent in music production, with ML tools offering unprecedented creative outcomes, high-quality processing, or sped-up workflows, as seen in both academic research [1, 2] and commercial products [3, 4]. However, their substantial computational demands create significant barriers for widespread adoption and further development. Currently, musical AI models are designed to run locally on the CPUs of average computers because musicians require real-time processing capabilities. Additionally, developing audio models that effectively utilize hardware accelerators remains a significant technical challenge [2]. This dual constraint forces developers to create computationally constrained AI models that are still substantially more resource-intensive than traditional audio plugins, forcing musicians into costly hardware upgrades or, conversely, limiting the number of tracks they can process. By devising new ML solutions that leverage accelerators commonly found in consumer computers and embedding them in audio plugins, new avenues will open for developing more powerful musical AI models that surpass both traditional audio synthesis and current CPU-limited implementations. Furthermore, models and architectures that exploit hardware accelerators for real-time data processing could benefit other fields that require responsive performance, such as live video processing, extended reality, and real-time scientific simulations.

[1] Nercessian, S., McClellan, R., Goldsmith, C., Fink, A. M., and LaPenn, N. (2023). “Real-time singing voice conversion plug-in,” in Proceedings of the 26th International Conference on Digital Audio Effects.

[2] Hoopes, J., Chalmers, B., and Zappi, V. (2024). “Neural audio processing on Android phones,” in Proceedings of the 27th International Conference on Digital Audio Effects

[3] https://neutone.ai/fx

[4] https://www.native-instruments.com/en/products/komplete/guitar/guitar-rig-7-pro/

The current project is attempting to implement an AI-based version of the TS9 distortion pedal. The model was trained using Automated-GuitarAmpModelling (https://github.com/Alec-Wright/Automated-GuitarAmpModelling/tree/main). The model is loaded and processed using RTNeural (https://github.com/jatinchowdhury18/RTNeural/tree/main) and an adaptation of NeuralPi (https://github.com/GuitarML/NeuralPi). The audio effect is being tested on a JUCE audio plugin.

Build files have been ignored due to their size and system dependence. Please change the CMakeLists.txt to match your path to RTNeural and JUCE, then build using CMake.
