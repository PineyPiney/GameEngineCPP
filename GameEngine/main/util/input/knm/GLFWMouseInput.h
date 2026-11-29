#pragma once

#include "MouseInput.h"

namespace pge {
	class GLFWMouseInput : public MouseInput {

	public:
		GLFWMouseInput(Window* window);

		static Input* create(Window* window);

	protected:
		bool firstMouse = true;

		void processCursorPos(CursorPosition& pos);
	};
}
