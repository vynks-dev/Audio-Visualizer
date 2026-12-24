#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>

#include "rendering/VertexArray.h"
#include "rendering/IndexBuffer.h"
#include "rendering/Shader.h"
#include "rendering/VertexBuffer.h"
#include "rendering/Camera.h"

#define SPECTRO_FREQ_START 20
#define SPECTRO_FREQ_END 20000

class Test {

    public:
        Test(int windowWidth, int windowHeight, std::string windowName);
        virtual ~Test();
        virtual void update() {}
        virtual void render() {}
        GLFWwindow* getWindow() {return window;}

        void run();
    private:
        GLFWwindow* window;
        int targetFrameRate = 60;

};

class BasicExample : public Test {
    public:
        BasicExample();
        ~BasicExample();
        void update() override;
        void render() override;
    private:
        glm::mat4 proj;
        VertexArray vao;
        IndexBuffer ibo;
        VertexBuffer positionVbo;
        VertexBuffer barHeightVbo;
        ShaderProgram shader;
        std::vector<float> freqData;
};

class PillarExample : public Test {
    public:
        PillarExample();
        ~PillarExample();
        void update() override;
        void render() override;
    private:
        Camera camera;
        
        VertexArray barsVao;
        IndexBuffer barsIbo;
        VertexBuffer positionVbo;
        VertexBuffer barHeightVbo;
        ShaderProgram barsShader;
        
        VertexArray floorVao;
        IndexBuffer floorIbo;
        VertexBuffer floorVbo;
        ShaderProgram floorShader;
        
        std::vector<float> freqData;
        float barsCenterX;
};