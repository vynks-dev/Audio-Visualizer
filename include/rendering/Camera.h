#pragma once

#include <glm/glm.hpp>

class Camera {
    public:
        void setProjectionMatrix(float fov, float aspectRatio);
        void lookAt(glm::vec3 target);
        void setPositon(glm::vec3 pos);
        void translate(glm::vec3 translation);
        void moveUp(float distance);
        void moveForwards(float distance);
        void moveRight(float distance);
        glm::mat4 getVPmatrix();
    private:
        glm::mat4 proj;
        glm::vec3 position;
        glm::vec3 direction;
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
};