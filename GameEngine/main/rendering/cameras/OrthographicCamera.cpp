#pragma once

#include "OrthographicCamera.h"

pge::OrthographicCamera::OrthographicCamera(Window* window, glm::vec3 pos, glm::vec3 up, float height) : Camera(window->getAspectRatio(), pos, up) {
    setHeight(height);
}

void pge::OrthographicCamera::setHeight(float height) {
    this->height = fmaxf(height, 0.001f);
}

glm::vec2 pge::OrthographicCamera::screenToWorld(glm::vec2 pos) const {
    return (glm::vec2(0.5) * pos * getSpan()) + glm::vec2(cameraPos);
}
glm::vec2 pge::OrthographicCamera::worldToScreen(glm::vec2 pos) const{
    return (pos - glm::vec2(cameraPos)) / (getSpan() * glm::vec2(0.5));
}

glm::mat4 pge::OrthographicCamera::getProjection() const {
    glm::vec2 extents = getSpan() * glm::vec2(0.5);
    return glm::ortho(-extents.x, extents.x, -extents.y, extents.y, range.x, range.y);
}
glm::vec2 pge::OrthographicCamera::getSpan() const {
    return glm::vec2(aspectRatio * height, height);
}
pge::Ray pge::OrthographicCamera::getRay(glm::vec2* point) const {
    return Ray(glm::vec3(screenToWorld(*point), cameraPos.z), cameraFront);
}
