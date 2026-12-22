#include <portaudio.h>
#include <iostream>
#include <cassert>
#include <cmath>

#include "audio/AudioUtils.h"
#include "audio/AudioManager.h"

void initPortAudio() {
    PaError err;
    err = Pa_Initialize();
    checkError(err);
}

void checkError(PaError err) {
    if (err != paNoError) {
        std::cout << "PortAudio error: " << Pa_GetErrorText(err) << std::endl;
        exit(EXIT_FAILURE);
    }
}

void outputAllDeviceInfo() {
    int numDevices =  Pa_GetDeviceCount();

    if (numDevices < 0) {
        std::cout << "Error getting devices" << std::endl;
        exit(EXIT_FAILURE);
    } else if (numDevices == 0) {
        std::cout << "No audio devices found" << std::endl;
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < numDevices; i++) {
        outputDeviceInfo(i);
    }
}

void outputDeviceInfo(int device) {
    auto deviceInfo = Pa_GetDeviceInfo(device);
    std::cout << "Device: " << device << std::endl;
    std::cout << "  Name: " << deviceInfo->name << std::endl;
    std::cout << "  Max Input Channels: " << deviceInfo->maxInputChannels << std::endl;
    std::cout << "  Max Output Channels: " << deviceInfo->maxOutputChannels << std::endl;
    std::cout << "  Default Sample Rate: " << deviceInfo->defaultSampleRate << std::endl;
}

std::vector<double> calcualteDFTIndexes(int startFreq, int endFreq, int count, int bufferSize, int sampleRate) {
    std::vector<double> dftIndexes(count + 1);
    double endToStartFreqRatio = endFreq / startFreq;
    double sampleRatio = bufferSize / (double)sampleRate;

    for (int i = 0; i <= count; i++) {
        // Sample frequency data logarithmically (humans peceive pitch logarithmically)
        double proportion = i / (double)count;
        double tartgetFreq = startFreq * std::pow(endToStartFreqRatio, proportion);
        dftIndexes[i] = std::min(sampleRatio * tartgetFreq, bufferSize/2.0-1);
    }
    return dftIndexes;
}

// Gaussian filter kernal. Kernal size must be odd.
std::vector<double> createKernal(int kernalSize, float fwhm) {
    assert(kernalSize % 2 == 1);
    std::vector<double> kernal(kernalSize);

    double sigma = fwhm2sigma(fwhm);
    double s = 2.0 * sigma * sigma;

    for (int i = 0; i < kernalSize; i++) {
        kernal[i] = std::exp(-std::pow(i - kernalSize / 2, 2) / s);
    }

    return kernal;
}

void smoothFrequencyData(const std::vector<double> &frequencyData, std::vector<double> &smoothedFrequencyData, int kernalSize, float fwhm) {
    auto kernal = createKernal(kernalSize, fwhm);

    for (int i = 0; i < frequencyData.size(); i++) {
        int startX = i - kernalSize/2;
        double newVal = 0.0, sum = 0.0;

        for (int kIdx = 0, x = startX; kIdx < kernalSize; kIdx++, x++) {
            if (x >= 0 && x < frequencyData.size()) {
                newVal += frequencyData[x] * kernal[kIdx];
                sum += kernal[kIdx];
            }
        }
        smoothedFrequencyData[i] = newVal / sum;
    }
}

double fwhm2sigma(float fwhm) {
    double sigma = fwhm / (std::sqrt(8*std::log(2)));
    return sigma;
}

double Lerp(double a, double b, double t) {
    return a + (b-a) * t;
}