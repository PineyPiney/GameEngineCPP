#include "GLFWMouseInput.h"

#include "../../../window/glfw/GLFWWindow.h"

pge::GLFWMouseInput::GLFWMouseInput(Window* window) : MouseInput(window) {
	glfwSetCursorPosCallback((GLFWwindow*)window->windowHandle, [](GLFWwindow* handle, double x, double y) {
		GLFWWindow* window = GLFWWindow::get(handle);
		auto size = window->getSize();
		float invX = 2.0f / (size.x - 1);
		float invY = 2.0f / (1 - size.y);

		float screenX = x * invX - 1;
		float screenY = y * invY + 1;

		GLFWMouseInput* mouse = window->getInputs().getInput<GLFWMouseInput>();

		CursorPosition newPos(screenX * window->getAspectRatio(), screenY, screenX, screenY, (int) x, (int) size.y - 1 - y);
		mouse->processCursorPos(newPos);

		mouse->cursorMoveCallback(newPos, mouse->cursorOffset);
	});
	glfwSetScrollCallback((GLFWwindow*)window->windowHandle, [](GLFWwindow* handle, double x, double y) {
		GLFWWindow* window = GLFWWindow::get(handle);
		glm::vec2 scroll(x, y);
		window->getInputs().getInput<GLFWMouseInput>()->mouseScrollCallback(scroll);
	});
	glfwSetMouseButtonCallback((GLFWwindow*)window->windowHandle, [](GLFWwindow* handle, int button, int action, int mods) {
		GLFWWindow* window = GLFWWindow::get(handle);
		window->getInputs().getInput<GLFWMouseInput>()->processMouseButtons(button, action, mods);
	});
}

void pge::GLFWMouseInput::processCursorPos(CursorPosition& pos) {
	if (firstMouse) {
		lastPos = pos;
		firstMouse = false;
		return;
	}
	cursorOffset = pos - lastPos;
	lastPos = pos;
}

pge::Input* pge::GLFWMouseInput::create(Window* window) {
	return new GLFWMouseInput(window);
}