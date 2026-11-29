#pragma once

#include <functional>

#include "../Input.h"
#include "../InputState.h"
#include "CursorPosition.h"

namespace pge {
	
	class Window;

	class MouseInput : public Input {

	public:
		MouseInput(Window* window);

		std::function<void(CursorPosition&, CursorPosition&)> cursorMoveCallback = [](auto, auto) {};
		std::function<void(glm::vec2&)> mouseScrollCallback = [](auto) {};
		std::function<void(InputState&, int)> mouseButtonCallback = [](auto, int) {};

		const CursorPosition& getLastPos();
		const CursorPosition& getCursorOffset();
		const std::map<short, float>& getButtonStates();

		void update() override;

		bool getButton(short button);

		void setCursorAt(const CursorPosition& pos, bool drag = false);

		void setCursorAt(const glm::vec2& pos, bool drag = false);

		void del() override {}

	protected:

		// Cursor
		CursorPosition lastPos{ 0, 0, 0, 0, 0, 0 };
		CursorPosition cursorOffset{ 0, 0, 0, 0, 0, 0 };
		std::map<short, float> buttonStates{};

		void processMouseButtons(short button, int action, uint8_t mods);

	private:

		Window* window;

	};
}