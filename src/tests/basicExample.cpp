#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

#include "tests/Test.h"
#include "rendering/Renderer.h"
#include "audio/AudioManager.h"

const int freqBarsCount = 25;
const float maxBarHeight = 0.7f; // % of the height of the screen
const float bodyWidth = 0.8f; // % of the width of the screen
const float barWidth = 0.9f;

BasicExample::BasicExample()
    :Test(640, 360, "Basic Example") {
    
    const float hToW = 9.0f/16.0f;
    proj = glm::ortho(
        -0.5f, 0.5f,
        -hToW / 2.0f, hToW / 2.0f,
        -1.0f, 1.0f
    );

    float h = maxBarHeight * hToW / 2.0f;

    float barStride = bodyWidth / freqBarsCount;
    float w = barStride * barWidth;
    float l = -0.5f + (1.0f-bodyWidth) / 2.0f + (1.0f-barWidth) / 2.0f * barStride;
    float r = l + w;


    float positions[8] = {
        l, -h,
        r, -h,
        r, h,
        l, h
    };

    unsigned char indices[6] {
        0, 1, 2,
        0, 2, 3
    };

    createVertexArray(vao);
    bindVertexArray(vao);
    createIndexBuffer(ibo, indices, 6, GL_UNSIGNED_BYTE);
    
    createVertexBuffer(positionVbo, positions, sizeof(positions), GL_STATIC_DRAW);
    createVertexBuffer(barHeightVbo, sizeof(float) * freqBarsCount, GL_DYNAMIC_DRAW);

    VertexBufferLayout positionLayout = createVertexBufferLayout();
    addVertexAttrib<glm::vec2>(positionLayout);
    addBufferToVertexArray(vao, positionVbo, positionLayout);
    
    VertexBufferLayout barHeightLayout = createVertexBufferLayout();
    addVertexAttrib<float>(barHeightLayout, 1, false);
    addBufferToVertexArray(vao, barHeightVbo, barHeightLayout, true);
    
    createShaderProgramFromFiles(shader, "data/shaders/basic_example/base.vert", "data/shaders/basic_example/base.frag");
    setShaderUniform<glm::mat4>(shader, "u_Mat", proj);
    setShaderUniform<float>(shader, "u_BarStride", barStride);

    OutputFreqParams params;
    params.bufferSize = 2048;
    params.callbackBufferSize = 512;
    params.startFreq = 10;
    params.endFreq = 20000;
    params.maxAmplitude = 2;
    params.count = freqBarsCount;
    params.growthFunc = AmplitudeEasing::instant();
    params.decayFunc = AmplitudeEasing::exponentialDecayToZero(10.0f);    
    params.smoothingFactor = 1.0f;
    params.smoothingKernalSize = 7;

    // AudioManager::startAudioPlayback("data/test_recordings/v1.wav", params);
    AudioManager::startAudioCapture(params);
}

BasicExample::~BasicExample() {
    AudioManager::endAudio();

    deleteVertexBuffer(positionVbo);
    deleteVertexBuffer(barHeightVbo);
    deleteIndexBuffer(ibo);
    deleteVertexArray(vao);
    deleteShaderProgram(shader);
    glfwTerminate();
}

void BasicExample::update() {
    AudioManager::calculateCurrentFrequencyData();
    std::vector<double> rawFreqData = AudioManager::getCurrentFrequencyData();
    std::vector<float> freqData(freqBarsCount);

    for (int i = 0; i < freqBarsCount; i++) {
        freqData[i] = static_cast<float>(rawFreqData[i]);
    }

    // double max = *std::max_element(freqData.begin(), freqData.end());
    setVertexBufferData(barHeightVbo, &freqData[0], sizeof(float) * freqBarsCount);
}

void BasicExample::render() {
    clearScreen();
    renderElementsInstanced(vao, ibo, shader, freqBarsCount);
}