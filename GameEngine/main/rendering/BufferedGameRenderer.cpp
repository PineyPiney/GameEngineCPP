#pragma once

#include "BufferedGameRenderer.h"
#include "../GameLogicI.h"

pge::BufferedGameRenderer::BufferedGameRenderer(Window* window) : WindowRendererI(window) {

}

const glm::ivec2* pge::BufferedGameRenderer::getViewportSize() const {
    return &viewportSize;
}
const glm::vec3* pge::BufferedGameRenderer::getViewPos() const {
    return &getCamera().getCameraPos();
}
float pge::BufferedGameRenderer::getAspectRatio() const {
    return aspectRatio;
}

void pge::BufferedGameRenderer::init() {
    getCamera().init();
    buffer.generate(window->getFramebufferSize());
}

void pge::BufferedGameRenderer::clearFrameBuffer(FrameBuffer& buffer) {
    buffer.bind();
    this->clear();
}

//template<typename G>
//void pge::BufferedGameRenderer<pge::GameLogicI>::updateAspectRatio(const WindowI* window, ObjectCollection& objects) {
//    camera.updateAspectRatio();
//    buffer.setSize(window->getFramebufferSize());
//}

void pge::BufferedGameRenderer::deleteFrameBuffers() {
    buffer.del();
}

void pge::BufferedGameRenderer::del() {
    deleteFrameBuffers();
}
