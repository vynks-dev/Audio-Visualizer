#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "tests/Test.h"
#include "rendering/Renderer.h"
#include "audio/AudioManager.h"

const int screenWidth = 1280;
const int screenHeight = 720;

const int freqBarsCount = 20;
const float maxBarHeight = 5.0f;
const float minBarHeight = 0.1f;
const float barSpacing = 0.2f;

const float cameraSpeed = 0.1f;

PillarExample::PillarExample()
    :Test(screenWidth, screenHeight, "Pillar Example") {

    float barVertexData[144] = {
        // Positions, Normals

        // Front
        -0.5f, 0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, 0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
         0.5f, 1.0f,  0.5f,  0.0f,  0.0f,  1.0f,
        -0.5f, 1.0f,  0.5f,  0.0f,  0.0f,  1.0f,
         
         // Top
        -0.5f, 1.0f,  0.5f,  0.0f,  1.0f,  0.0f,
         0.5f, 1.0f,  0.5f,  0.0f,  1.0f,  0.0f,
         0.5f, 1.0f, -0.5f,  0.0f,  1.0f,  0.0f,
        -0.5f, 1.0f, -0.5f,  0.0f,  1.0f,  0.0f,
         
         // Right
         0.5f, 0.0f,  0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, 0.0f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, 1.0f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, 1.0f,  0.5f,  1.0f,  0.0f,  0.0f,

         // Back
         0.5f, 0.0f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, 0.0f, -0.5f,  0.0f,  0.0f, -1.0f,
        -0.5f, 1.0f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f, 1.0f, -0.5f,  0.0f,  0.0f, -1.0f,

        // Bottom
         0.5f, 0.0f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, 0.0f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, 0.0f, -0.5f,  0.0f, -1.0f,  0.0f,
         0.5f, 0.0f, -0.5f,  0.0f, -1.0f,  0.0f,

        // Left
        -0.5f, 0.0f, -0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, 0.0f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, 1.0f,  0.5f, -1.0f,  0.0f,  0.0f,
        -0.5f, 1.0f, -0.5f, -1.0f,  0.0f,  0.0f,
    };
    
    unsigned char barIndices[36] {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20
    };

    float floorVertexData[12] {
        -5.0f, 0.0f,  10.0f, 
         30.0f, 0.0f,  10.0f,
         30.0f, 0.0f, -10.0f,
        -5.0f, 0.0f, -10.0f,
    };

    unsigned char floorIndices[6] {
        0, 1, 2, 2, 3, 0
    };

    initRendering3D();
    setScreenColor({0.38f, 0.694f, 0.929f});

    camera.setProjectionMatrix(45.0f, (float)screenWidth / screenHeight);
    barsCenterX = (barSpacing * (freqBarsCount - 1) + freqBarsCount) / 2.0f;
    camera.setPositon({barsCenterX, 2.0f, 20.0f});


    createVertexArray(barsVao);
    bindVertexArray(barsVao);
    createIndexBuffer(barsIbo, barIndices, 72, GL_UNSIGNED_BYTE);

    createVertexBuffer(positionVbo, barVertexData, sizeof(barVertexData), GL_STATIC_DRAW);
    createVertexBuffer(barHeightVbo, sizeof(float) * freqBarsCount, GL_DYNAMIC_DRAW);

    VertexBufferLayout positionLayout = createVertexBufferLayout();
    addVertexAttrib<glm::vec3>(positionLayout);
    addVertexAttrib<glm::vec3>(positionLayout);
    addBufferToVertexArray(barsVao, positionVbo, positionLayout);

    VertexBufferLayout barHeightLayout = createVertexBufferLayout();
    addVertexAttrib<float>(barHeightLayout, 1, false);
    addBufferToVertexArray(barsVao, barHeightVbo, barHeightLayout, true);


    createVertexArray(floorVao);
    bindVertexArray(floorVao);
    createIndexBuffer(floorIbo, floorIndices, 6, GL_UNSIGNED_BYTE);

    createVertexBuffer(floorVbo, floorVertexData, sizeof(floorVertexData), GL_STATIC_DRAW);
    VertexBufferLayout floorPositionLayout = createVertexBufferLayout();
    addVertexAttrib<glm::vec3>(floorPositionLayout);
    addBufferToVertexArray(floorVao, floorVbo, floorPositionLayout);


    createShaderProgramFromFiles(barsShader, "data/shaders/pillar_example/bars.vert", "data/shaders/pillar_example/base.frag");
    setShaderUniform<glm::vec2>(barsShader, "u_BarHeightRange", {minBarHeight, maxBarHeight});
    setShaderUniform<float>(barsShader, "u_BarSpacing", barSpacing);

    createShaderProgramFromFiles(floorShader, "data/shaders/pillar_example/floor.vert", "data/shaders/pillar_example/base.frag");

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

    AudioManager::startAudioCapture(params);
}

PillarExample::~PillarExample() {
    AudioManager::endAudio();

    deleteVertexBuffer(positionVbo);
    deleteVertexBuffer(barHeightVbo);
    deleteIndexBuffer(barsIbo);
    deleteVertexArray(barsVao);
    deleteShaderProgram(barsShader);

    deleteVertexBuffer(floorVbo);
    deleteIndexBuffer(floorIbo);
    deleteVertexArray(floorVao);
    deleteShaderProgram(floorShader);

    glfwTerminate();
}

void PillarExample::update() {
    AudioManager::calculateCurrentFrequencyData();
    AudioManager::getCurrentFrequencyData(freqData);
    setVertexBufferData(barHeightVbo, &freqData[0], sizeof(float) * freqBarsCount);

    if (glfwGetKey(getWindow(), GLFW_KEY_SPACE) == GLFW_PRESS)      camera.moveUp(cameraSpeed);
    if (glfwGetKey(getWindow(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) camera.moveUp(-cameraSpeed);
    if (glfwGetKey(getWindow(), GLFW_KEY_W) == GLFW_PRESS)          camera.moveForwards(cameraSpeed);
    if (glfwGetKey(getWindow(), GLFW_KEY_S) == GLFW_PRESS)          camera.moveForwards(-cameraSpeed);
    if (glfwGetKey(getWindow(), GLFW_KEY_D) == GLFW_PRESS)          camera.moveRight(cameraSpeed);
    if (glfwGetKey(getWindow(), GLFW_KEY_A) == GLFW_PRESS)          camera.moveRight(-cameraSpeed);

    camera.lookAt(glm::vec3(barsCenterX, minBarHeight, 0.0f));
}

void PillarExample::render() {
    clearScreenDepthBuffer();
    const glm::mat4 &VP = camera.getVPmatrix();
    
    setShaderUniform<glm::mat4>(barsShader, "u_Mat", VP);
    renderElementsInstanced(barsVao, barsIbo, barsShader, freqBarsCount);

    setShaderUniform<glm::mat4>(floorShader, "u_Mat", VP);
    renderElements(floorVao, floorIbo, floorShader);
}