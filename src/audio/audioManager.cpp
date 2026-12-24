#include <algorithm>
#include <cassert>

#include "audio/AudioManager.h"
#include "audio/AudioUtils.h"
#include "audio/AudioCallbacks.h"

AudioFile<double> AudioManager::audioFile;

OutputFreqParams AudioManager::outputFreqParams;
std::vector<double> AudioManager::lerpedFrequencyData;

AudioCallbackData *AudioManager::audioCallbackData;
PaStreamParameters AudioManager::streamParameters;
PaStream* AudioManager::stream;

void AudioManager::init(OutputFreqParams a_outputFreqParams) {
    if (a_outputFreqParams.bufferSize < a_outputFreqParams.callbackBufferSize) {
        std::cout << "callbackBufferSize cannot be greater than bufferSize" << std::endl;
        assert(false);
    }

    initPortAudio();
    outputFreqParams = a_outputFreqParams;
    lerpedFrequencyData.assign(outputFreqParams.count, 0.0);
}

void AudioManager::startAudioPlayback(const std::string &filePath, OutputFreqParams a_outputFreqParams) {
    init(a_outputFreqParams);

    audioFile.load(filePath);
    int outputDevice = Pa_GetDefaultOutputDevice();
    const PaDeviceInfo *deviceInfo = Pa_GetDeviceInfo(outputDevice);
    int channelCount = std::min(audioFile.getNumChannels(), deviceInfo->maxOutputChannels);

    audioCallbackData = new AudioOutputCallbackData{
        nullptr,
        (double*)calloc(outputFreqParams.bufferSize, sizeof(double)),
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        outputFreqParams.bufferSize,
        channelCount,
        (double)audioFile.getSampleRate(),
        &outputFreqParams,
        calcualteDFTIndexes(outputFreqParams.startFreq, outputFreqParams.endFreq, outputFreqParams.count, outputFreqParams.bufferSize, audioFile.getSampleRate()),
        new double[outputFreqParams.count],
        new double[outputFreqParams.count],
        std::chrono::high_resolution_clock::now(), &audioFile, 0
    };

    createFFTwPlan();

    memset(&streamParameters, 0, sizeof(streamParameters));
    streamParameters.channelCount = channelCount;
    streamParameters.device = outputDevice;
    streamParameters.hostApiSpecificStreamInfo = nullptr;
    streamParameters.sampleFormat = paFloat32;
    streamParameters.suggestedLatency = deviceInfo->defaultLowOutputLatency;

    startStream(nullptr, &streamParameters, audioOutputCallback);
}

void AudioManager::startAudioCapture(OutputFreqParams a_outputFreqParams, int targetInputChannelCount) {
    init(a_outputFreqParams);

    int inputDevice = Pa_GetDefaultInputDevice();
    const PaDeviceInfo *deviceInfo = Pa_GetDeviceInfo(inputDevice);
    int inputChannelCount = std::min(targetInputChannelCount, deviceInfo->maxInputChannels);

    audioCallbackData = new AudioCallbackData{
        nullptr,
        (double*)calloc(outputFreqParams.bufferSize, sizeof(double)),
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        outputFreqParams.bufferSize,
        inputChannelCount,
        deviceInfo->defaultSampleRate,
        &outputFreqParams,
        calcualteDFTIndexes(outputFreqParams.startFreq, outputFreqParams.endFreq, outputFreqParams.count, outputFreqParams.bufferSize, deviceInfo->defaultSampleRate),
        new double[outputFreqParams.count],
        new double[outputFreqParams.count],
        std::chrono::high_resolution_clock::now(),
    };

    createFFTwPlan();

    memset(&streamParameters, 0, sizeof(streamParameters));
    streamParameters.channelCount = inputChannelCount;
    streamParameters.device = inputDevice;
    streamParameters.hostApiSpecificStreamInfo = nullptr;
    streamParameters.sampleFormat = paFloat32;
    streamParameters.suggestedLatency = deviceInfo->defaultLowInputLatency;

    startStream(&streamParameters, nullptr, audioInputCallback);
}

void AudioManager::endAudio() {
    PaError err;
    err = Pa_StopStream(stream);
    checkError(err);

    err = Pa_CloseStream(stream);
    checkError(err);

    err = Pa_Terminate();
    checkError(err);

    fftw_destroy_plan(audioCallbackData->plan);
    fftw_free(audioCallbackData->in);
    fftw_free(audioCallbackData->out);
    delete[] audioCallbackData->frequencyData;
    delete[] audioCallbackData->prevFrequencyData;
    delete audioCallbackData;
}


void AudioManager::createFFTwPlan() {
    memset(audioCallbackData->frequencyData, 0, sizeof(double) * outputFreqParams.count);
    memset(audioCallbackData->prevFrequencyData, 0, sizeof(double) * outputFreqParams.count);

    if (audioCallbackData->in == NULL || audioCallbackData->out == NULL) {
        std::cout << "Could not allocated data to FFTW buffers";
        assert(false);
    }

    // Set the transformation to perform
    audioCallbackData->plan = fftw_plan_r2r_1d(outputFreqParams.bufferSize, audioCallbackData->in, audioCallbackData->out, FFTW_R2HC, FFTW_ESTIMATE);
}

void AudioManager::startStream(const PaStreamParameters *inputParams, const PaStreamParameters *outputParams, PaStreamCallback *streamCallback) {
    PaError err;
    err = Pa_OpenStream(
        &stream,
        inputParams,
        outputParams,
        audioCallbackData->sampleRate,
        outputFreqParams.callbackBufferSize,
        paNoFlag,
        streamCallback,
        audioCallbackData
    );
    checkError(err);

    err = Pa_StartStream(stream);
    checkError(err);
}

void AudioManager::calculateCurrentFrequencyData() {
    // Interpolate frequency data
    auto curTime = std::chrono::high_resolution_clock::now();
    double timePerBuffer = (double)outputFreqParams.bufferSize / audioCallbackData->sampleRate;
    double alpha = std::chrono::duration<double>(curTime - audioCallbackData->lastUpdateTime).count() / timePerBuffer;
    alpha = std::clamp(alpha, 0.0, 1.0);

    for (int i = 0; i < outputFreqParams.count; i++) {
        lerpedFrequencyData[i] = Lerp(audioCallbackData->prevFrequencyData[i], audioCallbackData->frequencyData[i], alpha);
    }
}

void AudioManager::getCurrentFrequencyData(std::vector<double> &frequencyData) {
    frequencyData.resize(outputFreqParams.count);
    smoothFrequencyData(lerpedFrequencyData, frequencyData, outputFreqParams.smoothingKernalSize, outputFreqParams.smoothingFactor);
}

void AudioManager::getCurrentFrequencyData(std::vector<float> &frequencyData) {
    frequencyData.resize(outputFreqParams.count);
    std::vector<double> smoothedFrequencyData(outputFreqParams.count);
    smoothFrequencyData(lerpedFrequencyData, smoothedFrequencyData, outputFreqParams.smoothingKernalSize, outputFreqParams.smoothingFactor);

    for (int i = 0; i < smoothedFrequencyData.size(); i++) {
        frequencyData[i] = static_cast<float>(smoothedFrequencyData[i]);
    }
}