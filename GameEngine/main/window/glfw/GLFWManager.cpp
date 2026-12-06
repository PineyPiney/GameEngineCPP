#pragma once

#include <stdio.h>

#include "GLFWManager.h"

#include "../../util/GameEngineLogger.h"
#include "../../util/input/knm/GLFWKeyboardInput.h"
#include "../../util/input/knm/GLFWMouseInput.h"

void pge::GLFWManager::init() {
	GLFWerrorfun cb = [](int code, const char* desc) {
		GameEngineLogger::error("Encountered GLFW Error " + std::to_string(code) + ": " + desc);
	};	
	glfwSetErrorCallback(cb);
	
	if (!glfwInit()) {
		cb(0, "Failed to Initialise GLFW");
	}
}

pge::GLFWWindow* pge::GLFWManager::createWindow(const char* title, int width, int height, WindowProperties* properties) {
	
	std::map<int, int> hints = {
		{GLFW_VISIBLE, properties->isVisible}
	};

	std::vector<std::function<Input* (Window*)>> inputs{};
	inputs.push_back(GLFWKeyboardInput::create);
	inputs.push_back(GLFWMouseInput::create);
	GLFWWindow* window = new GLFWWindow(title, width, height, properties->isFullscreen, properties->isVSync, inputs, hints);

	if (properties->graphics == Graphics::OPENGL) {

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			GameEngineLogger::error("Failed to initialise glad");
			return NULL;
		}

		if (properties->isVSync) glfwSwapInterval(1);
	}

	glfwShowWindow(window->windowHandle);

	return window;
}

void pge::GLFWManager::del() {
	glfwTerminate();
}

pge::GLFWManager& pge::GLFWManager::getInstance() {
	static GLFWManager instance;
	return instance;
}