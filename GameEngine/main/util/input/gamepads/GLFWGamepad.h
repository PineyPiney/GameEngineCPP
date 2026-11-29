#pragma once

#include <GLFW/glfw3.h>

#include "Gamepad.h"

namespace pge {
	class GLFWGamepad : public Gamepad {
	public:

		GLFWGamepad(int id, GamepadInput* input);
		~GLFWGamepad();

		GLFWgamepadstate state{};

		void update() override;

		uint8_t getDpadState() const;

		void del() override;
	};
}