#pragma once

#include "PerspectiveCamera.h"
//#include "../../util/extension_functions/PrimitiveExtensions.h"
#include "../../util/maths/maths.h"

pge::PerspectiveCamera::PerspectiveCamera(Window* window, glm::vec3 pos, glm::vec3 up, double yaw, double pitch, float fov) : Camera(window, pos, up), cameraYaw(yaw), cameraPitch(pitch) {
    setFOV(fov);
}

glm::vec3 pge::PerspectiveCamera::screenToWorld(glm::vec2& screenPos) const {
    glm::mat4 pv = getProjection() * getView();
    glm::mat4 invPV = glm::inverse(pv);
    glm::vec4 pos = glm::vec4(screenPos * pv[3][3], pv[3][2], pv[3][3]);
    glm::vec4 worldPos = invPV * pos;
    return glm::vec3(worldPos);
}

glm::vec2 pge::PerspectiveCamera::worldToScreen(glm::vec3& worldPos) const {
    glm::mat4 pv = getProjection() * getView();
    glm::vec4 pos = pv * glm::vec4(worldPos, 1);
    return glm::vec2(pos / pos.w);
}

glm::mat4 pge::PerspectiveCamera::getProjection() const {
    return glm::perspective((float)(FOV * DEG2RAD), window->getAspectRatio(), range.x, range.y);
}

glm::vec2 pge::PerspectiveCamera::getSpan() const {
    double backgroundVerticalSpan = 2 * tan(FOV * 0.017 * 0.5);
    double backgroundHorizontalSpan = backgroundVerticalSpan * window->getAspectRatio();
    return glm::vec2(backgroundHorizontalSpan, backgroundVerticalSpan);
}

pge::Ray pge::PerspectiveCamera::getRay(glm::vec2* point) const {
    glm::vec3 worldPos = screenToWorld(*point);
    glm::vec3 dir = glm::normalize(worldPos - cameraPos);
    return Ray(cameraPos, dir);
}

void pge::PerspectiveCamera::updateCameraVectors() {
    //eulerToVector(cameraYaw * DEG2RAD, cameraPitch * DEG2RAD, &cameraFront);
    Camera::updateCameraVectors();
}

void pge::PerspectiveCamera::setFOV(float fov) {
    //FOV = (float)coerceIn(fov, 0.1, 180);
}
