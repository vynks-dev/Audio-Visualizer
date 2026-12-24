#pragma once

#include <AudioFile/AudioFile.h>
#include <portaudio.h>
#include <fftw3.h>
#include <string>
#include <vector>
#include <chrono>

#include "audio/AmplitudeEasing.h"

struct OutputFreqParams {
    int bufferSize;
    int callbackBufferSize;
    int startFreq;
    int endFreq;
    int maxAmplitude;
    int count;
    EasingFunc growthFunc;
    EasingFunc decayFunc;
    float smoothingFactor;
    int smoothingKernalSize;
};

struct AudioCallbackData {
    fftw_plan plan;
    double* in;
    double* out;
    int dftBufferSize;

    int channelCount;
    double sampleRate;
    const OutputFreqParams* outputFreqParams;
    const std::vector<double> dftIndexes;
    double* frequencyData;
    double* prevFrequencyData;
    std::chrono::steady_clock::time_point lastUpdateTime;
};

struct AudioOutputCallbackData : AudioCallbackData {
    const AudioFile<double> *audioFile;
    int cursor;
};


class AudioManager {
    public:
        static void startAudioPlayback(const std::string &filePath, OutputFreqParams a_outputFreqParams);
        static void startAudioCapture(OutputFreqParams a_outputFreqParams, int targetInputChannelCount = 2);
        static void endAudio();
        static void calculateCurrentFrequencyData();
        static void getCurrentFrequencyData(std::vector<double> &frequencyData);
        static void getCurrentFrequencyData(std::vector<float> &frequencyData);

    private:
        static AudioFile<double> audioFile;

        static OutputFreqParams outputFreqParams;
        static std::vector<double> lerpedFrequencyData;

        static AudioCallbackData *audioCallbackData;
        static PaStreamParameters streamParameters;
        static PaStream *stream;
    private:
        static void init(OutputFreqParams a_outputFreqParams);
        static void createFFTwPlan();
        static void startStream(const PaStreamParameters *inputParams, const PaStreamParameters *outputParams, PaStreamCallback *streamCallback);
};