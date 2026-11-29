#pragma once

#include "Camera.h"
//#include "../../util/maths/maths.h"
#include "../../util/maths/glm_maths.h"

pge::Camera::Camera(Window* window, glm::vec3 pos, glm::vec3 up) {
    this->window = window;
    cameraPos = glm::vec3();
    cameraUp = up;

    cameraFront = glm::vec3(0, 0, -1);
    cameraRight = glm::vec3();

    cameraMinPos = glm::vec3(-1e38f);
    cameraMaxPos = glm::vec3(1e38f);

    range = glm::vec2(0.1, 1000);

    setPos(pos);
}

void pge::Camera::init() {
    updateCameraVectors();
}

void pge::Camera::setPos(glm::vec3& pos) {
    cameraPos = coerceIn(pos, cameraMinPos, cameraMaxPos);
}

void pge::Camera::translate(glm::vec3& vec) {
    glm::vec3 newPos = cameraPos + vec;
    cameraPos = coerceIn(newPos, cameraMinPos, cameraMaxPos);
}

void pge::Camera::translate(glm::vec2& vec) {
    glm::vec3 newPos = cameraPos + glm::vec3(vec, 0);
    cameraPos = coerceIn(newPos, cameraMinPos, cameraMaxPos);
}

void pge::Camera::updateCameraVectors() {
    auto a = glm::cross(cameraFront, cameraUp);
    auto n = glm::normalize(a);
    cameraRight = glm::normalize(glm::cross(cameraFront, cameraUp));

}

void pge::Camera::updateAspectRatio() {}

glm::mat4 pge::Camera::getView() const {
    return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void pge::Camera::del() {}