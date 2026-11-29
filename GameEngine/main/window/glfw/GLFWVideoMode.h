#pragma once

#include "../VideoMode.h"

#include <GLFW/glfw3.h>

namespace pge {
	class GLFWVideoMode : public VideoMode {
	public:
		GLFWVideoMode(GLFWvidmode glfw);

		int getWidth() const override;
		int getHeight() const override;
		float getRefreshRate() const override;

	private:
		GLFWvidmode glfw;
	};
}
