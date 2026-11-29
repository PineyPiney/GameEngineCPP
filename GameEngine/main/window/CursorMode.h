#pragma once

#include <algorithm>

#include <GLFW/glfw3.h>

static int glfwCursorModes[4] = {
	GLFW_CURSOR_NORMAL,
	GLFW_CURSOR_DISABLED,
	GLFW_CURSOR_HIDDEN,
	GLFW_CURSOR_CAPTURED
};

namespace pge {
	enum CursorMode {
		NORMAL,
		DISABLED,
		HIDDEN,
		CAPTURED
	};

	static int getCursorModeGLFW(CursorMode value) {
		return glfwCursorModes[value];
	}

	static CursorMode cursorModeFromGLFW(int value) {
		auto index = std::distance(glfwCursorModes, std::find(glfwCursorModes, glfwCursorModes + 11, value));
		return (CursorMode) index;
	}
}
