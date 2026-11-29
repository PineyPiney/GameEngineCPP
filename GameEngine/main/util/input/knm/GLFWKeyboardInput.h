#pragma once

#include "KeyboardInput.h"

namespace pge {
	class GLFWKeyboardInput : public KeyboardInput {
	public:
		GLFWKeyboardInput(Window* window);

		void update() override {}
		void del() override {}

		static Input* create(Window* window);
	};
}