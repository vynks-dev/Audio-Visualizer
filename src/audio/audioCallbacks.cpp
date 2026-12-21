#include <fftw3.h>
#include <cstring>
#include <algorithm>

#include "audio/AudioCallbacks.h"
#include "audio/AudioManager.h"
#include "audio/AudioUtils.h"

static void updateFrequencyData(AudioCallbackData* callbackData) {
    // Perform dft
    fftw_execute(callbackData->plan);
    // callbackData->out[0] = callbackData->out[1]; // Get rid of bias or smn
    callbackData->out[0] = 0;

    // Update frequency data
    double* out = callbackData->out;
    double* frequencyData = callbackData->frequencyData;
    const auto &outputFreqParams = *callbackData->outputFreqParams;
    const auto dftIndexes = callbackData->dftIndexes;

    memcpy(callbackData->prevFrequencyData, frequencyData, sizeof(double) * outputFreqParams.count);

    for (int i = 0; i < outputFreqParams.count; i++) {
        double targetHeight = 0.0;
        double maxAmp = outputFreqParams.maxAmplitude;

        double dftIdxL = dftIndexes[i];
        double dftIdxR = dftIndexes[i + 1];
        int dftIdxStart = std::floor(dftIdxL);
        int dftIdxEnd = std::ceil(dftIdxR);

        assert(dftIdxStart != dftIdxEnd);
        if (dftIdxStart == dftIdxEnd-1) {
            targetHeight = Lerp(out[dftIdxStart], out[dftIdxEnd], (dftIdxL + dftIdxR) / 2 - dftIdxStart);
            targetHeight = std::clamp(targetHeight, 0.0, maxAmp) / maxAmp;
        } else {
            for (int dftIdx = dftIdxStart; dftIdx < dftIdxEnd; dftIdx++) {
                if (dftIdx == dftIdxStart) targetHeight += std::clamp(Lerp(out[dftIdx], out[dftIdxStart+1], dftIdxL - dftIdxStart), 0.0, maxAmp);
                else if (dftIdx == dftIdxEnd-1) targetHeight += std::clamp(Lerp(out[dftIdx], out[dftIdxEnd], dftIdxR+1 - dftIdxEnd), 0.0, maxAmp);
                else targetHeight += std::clamp(out[dftIdx], 0.0, maxAmp);
            }

            // Normalize
            targetHeight /= (dftIdxEnd - dftIdxStart) * maxAmp;
        }

        double dt = outputFreqParams.callbackBufferSize / callbackData->sampleRate;
        if (frequencyData[i] < targetHeight) frequencyData[i] = outputFreqParams.growthFunc(frequencyData[i], targetHeight, dt);
        else                                 frequencyData[i] = outputFreqParams.decayFunc(frequencyData[i], targetHeight, dt);
        frequencyData[i] = std::clamp(frequencyData[i], 0.0, 1.0);
    }
    callbackData->lastUpdateTime = std::chrono::high_resolution_clock::now();
}

int audioOutputCallback(
    const void *inputBuffer,
    void *outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo *timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData
) {
    (void)inputBuffer;
    float* audioOut = (float*)outputBuffer;
    AudioOutputCallbackData* callbackData = (AudioOutputCallbackData*)userData;
    const auto &file = *callbackData->audioFile;
    double* in = callbackData->in;
    int outputChannelCount = callbackData->channelCount;

    int offsetSize = callbackData->dftBufferSize - framesPerBuffer;
    memmove(in, in + framesPerBuffer, sizeof(double) * offsetSize);

    // Populate fftw in and audio output buffers
    // If outputChannelCount < audioFileChannelNum then use the average of the audio file channels in each channel of the auido output buffer
    for (int i = 0; i < framesPerBuffer; i++) {
        int fileIdx = i + callbackData->cursor;
        double channelSum = 0.0;
        double channelAvg;

        for (int inpChannelNum = 0; inpChannelNum < file.getNumChannels(); inpChannelNum++) {
            double sampleVal = 0.0;
            if (fileIdx < file.getNumSamplesPerChannel()) sampleVal = file.samples[inpChannelNum][fileIdx];
            if (outputChannelCount >= file.getNumChannels()) audioOut[i * outputChannelCount + inpChannelNum] = sampleVal;
            channelSum += sampleVal;
        }

        channelAvg = channelSum / file.getNumChannels();
        in[i + offsetSize] = channelAvg;

        if (outputChannelCount < file.getNumChannels())
            std::fill(audioOut + i * outputChannelCount, audioOut + (i+1) * outputChannelCount, (float)channelAvg);
    }

    callbackData->cursor += framesPerBuffer;
    callbackData->cursor = std::min(callbackData->cursor, file.getNumSamplesPerChannel());

    updateFrequencyData(callbackData);

    return 0;
}

int audioInputCallback(
    const void *inputBuffer,
    void *outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo *timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData
) {
    (void)outputBuffer;
    float* audioIn = (float*)inputBuffer;
    AudioCallbackData* callbackData = (AudioCallbackData*)userData;
    int channelCount = callbackData->channelCount;
    double* in = callbackData->in;

    // Populate in buffer for fftw
    int offsetSize = callbackData->dftBufferSize - framesPerBuffer;
    memmove(in, in + framesPerBuffer, sizeof(double) * offsetSize);

    for (int i = 0; i < framesPerBuffer; i++) {
        double channelSum = 0.0;
         for (int channelNum = 0; channelNum < channelCount; channelNum++) {
            channelSum += audioIn[i * channelCount + channelNum];
        }
        in[i + offsetSize] = channelSum / channelCount;
    }

    updateFrequencyData(callbackData);

    return 0;
}