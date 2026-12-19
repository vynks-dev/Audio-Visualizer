#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "tests/Test.h"
#include "rendering/Utils.h"

Test::Test(int windowWidth, int windowHeight, std::string windowName) {
    if (!glfwInit()) return;
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    window = glfwCreateWindow(windowWidth, windowHeight, windowName.c_str(), NULL, NULL);
    if (!window) {
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);


    if (glewInit() != GLEW_OK)
        std::cout << "Error initializing GLEW" << std::endl;

    GLCall(glViewport(0, 0, windowWidth, windowHeight));
}

Test::~Test() {
    glfwTerminate();
}

void Test::run() {

    const double fpsLimit = 1.0 / 60.0;
    double lastUpdateTime = 0.0f;


    while (!glfwWindowShouldClose(window)) {
        double currentTime = glfwGetTime();
        
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        
        if (currentTime - lastUpdateTime < fpsLimit) {
            glfwPollEvents();
            continue;
        }
        // if (shouldRender()) {
        //     glfwPollEvents();
        //     continue;
        // }

        lastUpdateTime = currentTime;

        update();
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}