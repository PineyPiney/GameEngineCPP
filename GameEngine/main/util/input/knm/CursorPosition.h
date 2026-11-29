#pragma once

#include <glm/vec2.hpp>

namespace pge {
	class Window;

	class CursorPosition {

	public:
		glm::vec2 position;
		glm::vec2 screenSpace;
		glm::ivec2 pixels;

		CursorPosition(float px, float py, float sx, float sy, int pxx, int pxy);

		CursorPosition(const glm::vec2 position, const glm::vec2 screenSpace, const glm::ivec2 pixels);

		CursorPosition(const glm::vec2 position, const Window* window);

		CursorPosition operator-(const CursorPosition& other);
	};
}

