
#include "GLFWKeyboardInput.h"

#include "../../../window/glfw/GLFWWindow.h"



pge::GLFWKeyboardInput::GLFWKeyboardInput(Window* window) : KeyboardInput(window) {
	glfwSetKeyCallback((GLFWwindow*)window->windowHandle, [](GLFWwindow* handle, int key, int scancode, int action, int mods) {
		GLFWWindow* window = GLFWWindow::get(handle);
		InputState input = InputState(key, ControlType::KEYBOARD, mods);
		window->getInputs().getInput<GLFWKeyboardInput>()->keyCallback(input, action);
	});
	glfwSetCharCallback((GLFWwindow*)window->windowHandle, [](GLFWwindow* handle, unsigned int codepoint) {
		GLFWWindow* window = GLFWWindow::get(handle);
		window->getInputs().getInput<GLFWKeyboardInput>()->charCallback(codepoint);
	});
}

pge::Input* pge::GLFWKeyboardInput::create(Window* window) {
	return new GLFWKeyboardInput(window);
}