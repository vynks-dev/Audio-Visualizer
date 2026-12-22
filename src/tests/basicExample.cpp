#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

#include "tests/Test.h"
#include "rendering/Renderer.h"
#include "audio/AudioManager.h"

const int freqBarsCount = 20;
const float maxBarHeightFrac = 1.0f; // % of the height of the screen
const float bodyWidthFrac = 0.8f; // % of the width of the screen
const float barWidthFrac = 0.8f;

const int screenWidth = 640*2;
const int screenHeight = 360;

const glm::vec3 gradientColors[4] { // BL, BR, TL, TR
    {0.082f, 0.239f, 0.6f},
    {0.157f, 0.792f, 0.969f},
    {0.0f, 0.451f, 1.0f},
    {0.212f, 0.522f, 0.612f}
};

BasicExample::BasicExample()
    :Test(screenWidth, screenHeight, "Basic Example") {
    
    const float hToW = (float)screenHeight/screenWidth;
    proj = glm::ortho(
        -0.5f, 0.5f,
        -hToW / 2.0f, hToW / 2.0f,
        -1.0f, 1.0f
    );

    float barStride = bodyWidthFrac / freqBarsCount;
    float w = barStride * barWidthFrac;
    float l = -0.5f + (1.0f-bodyWidthFrac) / 2.0f + (1.0f-barWidthFrac) / 2.0f * barStride;
    float r = l + w;


    float positions[16] = {
        l, -0.5f, -1.0f, -1.0f,
        r, -0.5f, 1.0f, -1.0f,
        r, 0.5f,  1.0f, 1.0f,
        l, 0.5f,  -1.0f, 1.0f,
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
    addVertexAttrib<glm::vec2>(positionLayout);
    addBufferToVertexArray(vao, positionVbo, positionLayout);
    
    VertexBufferLayout barHeightLayout = createVertexBufferLayout();
    addVertexAttrib<float>(barHeightLayout, 1, false);
    addBufferToVertexArray(vao, barHeightVbo, barHeightLayout, true);
    
    createShaderProgramFromFiles(shader, "data/shaders/basic_example/base.vert", "data/shaders/basic_example/base.frag");
    setShaderUniform<glm::mat4>(shader, "u_Mat", proj);
    setShaderUniformArray<glm::vec3>(shader, "u_GradientColors", 4, gradientColors);
    setShaderUniform<glm::vec2>(shader, "u_BoundingBoxFrac", {bodyWidthFrac, maxBarHeightFrac});
    setShaderUniform<float>(shader, "u_BarStride", barStride);
    setShaderUniform<float>(shader, "u_BarWidth", w);
    setShaderUniform<float>(shader, "u_AspectRatio", (float)screenWidth/screenHeight);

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