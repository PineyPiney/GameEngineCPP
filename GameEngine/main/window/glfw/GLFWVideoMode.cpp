#include "GLFWVideoMode.h"

pge::GLFWVideoMode::GLFWVideoMode(GLFWvidmode glfw) : glfw(glfw) {}

int pge::GLFWVideoMode::getWidth() const {
	return glfw.width;
}

int pge::GLFWVideoMode::getHeight() const {
	return glfw.height;
}

float pge::GLFWVideoMode::getRefreshRate() const {
	return (float) glfw.refreshRate;
}