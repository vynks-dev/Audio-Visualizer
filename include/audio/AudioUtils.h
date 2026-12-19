#pragma once

#include <vector>

void initPortAudio();
void checkError(PaError err);
void outputAllDeviceInfo();
void outputDeviceInfo(int device);
std::vector<double> calcualteDFTIndexes(int startFreq, int endFreq, int count, int bufferSize, int sampleRate);
std::vector<double> createKernal(int kernalSize, float fwhm);
void smoothFrequencyData(const std::vector<double> &frequencyData, std::vector<double> &smoothedFrequencyData, int kernalSize, float fwhm);
double fwhm2sigma(float fwhm);
double Lerp(double a, double b, double t);