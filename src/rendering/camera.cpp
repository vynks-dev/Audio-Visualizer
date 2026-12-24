#include <glm/gtc/matrix_transform.hpp>

#include "rendering/Camera.h"

void Camera::setProjectionMatrix(float fov, float aspectRatio) {
    proj = glm::perspective(glm::radians(fov), aspectRatio, 0.1f, 100.0f);
}

void Camera::lookAt(glm::vec3 target) {
    direction = glm::normalize(target - position);
}

void Camera::setPositon(glm::vec3 pos) {
    position = pos;
}

void Camera::translate(glm::vec3 translation) {
    position += translation;
}

void Camera::moveUp(float distance) {
    position.y += distance;
}

void Camera::moveForwards(float distance) {
    position += glm::normalize(glm::vec3(direction.x, 0.0f, direction.z)) * distance;
}

void Camera::moveRight(float distance) {
    position += glm::normalize(glm::cross(direction, up)) * distance;
}

glm::mat4 Camera::getVPmatrix() {
    glm::mat4 view = glm::lookAt(position, position + direction, up);
    return proj * view;
}