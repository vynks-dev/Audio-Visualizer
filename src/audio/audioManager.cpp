
#include <algorithm>
#include <cassert>

#include "audio/AudioManager.h"
#include "audio/AudioUtils.h"
#include "audio/AudioCallbacks.h"

AudioFile<double> AudioManager::audioFile;

OutputFreqParams AudioManager::outputFreqParams;
std::vector<double> AudioManager::lerpedFrequencyData;
std::vector<double> AudioManager::smoothedFrequencyData;

AudioCallbackData *AudioManager::audioCallbackData;
PaStreamParameters AudioManager::streamParameters;
PaStream* AudioManager::stream;

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024
#define NUM_CHANNELS 2

#define SPECTRO_FREQ_START 20
#define SPECTRO_FREQ_END 20000

void AudioManager::init(OutputFreqParams a_outputFreqParams) {
    initPortAudio();
    outputFreqParams = a_outputFreqParams;
    lerpedFrequencyData.assign(outputFreqParams.count, 0.0);
    smoothedFrequencyData.resize(outputFreqParams.count);
}

void AudioManager::startAudioPlayback(const std::string &filePath, OutputFreqParams a_outputFreqParams) {
    init(a_outputFreqParams);

    audioFile.load(filePath);
    int outputDevice = Pa_GetDefaultOutputDevice();

    audioCallbackData = new AudioOutputCallbackData{
        nullptr,
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        &outputFreqParams,
        calcualteDFTIndexes(outputFreqParams.startFreq, outputFreqParams.endFreq, outputFreqParams.count, outputFreqParams.bufferSize, audioFile.getSampleRate()),
        new double[outputFreqParams.count],
        new double[outputFreqParams.count],
        std::chrono::high_resolution_clock::now(), &audioFile, 0
    };

    createFFTwPlan();

    memset(&streamParameters, 0, sizeof(streamParameters));
    streamParameters.channelCount = audioFile.getNumChannels();
    streamParameters.device = outputDevice;
    streamParameters.hostApiSpecificStreamInfo = nullptr;
    streamParameters.sampleFormat = paFloat32;
    streamParameters.suggestedLatency = Pa_GetDeviceInfo(outputDevice)->defaultLowOutputLatency;

    startStream(nullptr, &streamParameters, audioOutputCallback);
}

void AudioManager::startAudioCapture(OutputFreqParams a_outputFreqParams) {
    init(a_outputFreqParams);

    int inputDevice = Pa_GetDefaultInputDevice();
    const PaDeviceInfo *deviceInfo = Pa_GetDeviceInfo(inputDevice);

    audioCallbackData = new AudioCallbackData{
        nullptr,
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        (double*)malloc(sizeof(double) * outputFreqParams.bufferSize),
        &outputFreqParams,
        calcualteDFTIndexes(outputFreqParams.startFreq, outputFreqParams.endFreq, outputFreqParams.count, outputFreqParams.bufferSize, deviceInfo->defaultSampleRate),
        new double[outputFreqParams.count],
        new double[outputFreqParams.count],
        std::chrono::high_resolution_clock::now()
    };

    createFFTwPlan();

    memset(&streamParameters, 0, sizeof(streamParameters));
    streamParameters.channelCount = std::min(2, deviceInfo->maxInputChannels);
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
    audioCallbackData->plan = fftw_plan_r2r_1d(outputFreqParams.bufferSize, audioCallbackData->in, audioCallbackData->out, FFTW_R2HC, FFTW_ESTIMATE);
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
        audioFile.getSampleRate(),
        outputFreqParams.bufferSize,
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
    double timePerBuffer = (double)outputFreqParams.bufferSize / audioFile.getSampleRate();
    double alpha = std::chrono::duration<double>(curTime - audioCallbackData->lastUpdateTime).count() / timePerBuffer;
    alpha = std::clamp(alpha, 0.0, 1.0);

    for (int i = 0; i < outputFreqParams.count; i++) {
        lerpedFrequencyData[i] = Lerp(audioCallbackData->prevFrequencyData[i], audioCallbackData->frequencyData[i], alpha);
    }
}

const std::vector<double>& AudioManager::getCurrentFrequencyData() {
    smoothFrequencyData(lerpedFrequencyData, smoothedFrequencyData, outputFreqParams.smoothingKernalSize, outputFreqParams.smoothingFactor);
    return smoothedFrequencyData;
}