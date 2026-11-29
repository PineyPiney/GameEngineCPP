#pragma once

#include "GLFWMonitor.h"
#include "../../util/GLFunc.h"

#include <GLFW/glfw3.h>


pge::GLFWMonitor::GLFWMonitor(GLFWmonitor* handle) : handle(handle == NULL ? glfwGetPrimaryMonitor() : handle) {}

GLFWmonitor* pge::GLFWMonitor::getHandle() const {
    return (GLFWmonitor*)handle;
}
glm::ivec2 pge::GLFWMonitor::getPos() const {
    return getVec2i<GLFWmonitor>((GLFWmonitor*) handle, glfwGetMonitorPos);
}
glm::ivec2 pge::GLFWMonitor::getPhysicalSize() const {
    return getVec2i<GLFWmonitor>(handle, glfwGetMonitorPhysicalSize);
}
glm::vec2 pge::GLFWMonitor::getContentScale() const {
    return getVec2<GLFWmonitor>(handle, glfwGetMonitorContentScale);
}
const char* pge::GLFWMonitor::getName() const {
    return glfwGetMonitorName(handle);
}
std::list<pge::VideoMode*> pge::GLFWMonitor::getVideoModes() const {
    int i;
    const GLFWvidmode* modes = glfwGetVideoModes(handle, &i);
    std::list<VideoMode*> list = {};
    for (; i > 0; --i) {
        list.push_back(new GLFWVideoMode(modes[i]));
    }
    return list;
}
pge::GLFWVideoMode* pge::GLFWMonitor::getVideoMode() const {
    return new GLFWVideoMode(*glfwGetVideoMode(handle));
}
const GLFWgammaramp* pge::GLFWMonitor::getGammaRamp() const {
    return glfwGetGammaRamp(handle);
}
void pge::GLFWMonitor::setGammaRamp(GLFWgammaramp* gammaRamp){
    glfwSetGammaRamp(handle, gammaRamp);
}

const pge::GLFWMonitor pge::GLFWMonitor::null = pge::GLFWMonitor(0L);
pge::GLFWMonitor pge::GLFWMonitor::primary = pge::GLFWMonitor();

pge::GLFWMonitor* pge::GLFWMonitor::getAllMonitors() {
    int i;
    GLFWmonitor** arr = glfwGetMonitors(&i);

    auto monitors = (GLFWMonitor*) malloc(i * sizeof(GLFWMonitor));
    for (; i > 0; i--) monitors[i] = GLFWMonitor(arr[i]);
    free(arr);

    return monitors;
}

void pge::GLFWMonitor::setMonitorCallback(GLFWmonitorfun callback) {
    glfwSetMonitorCallback(callback);
}
