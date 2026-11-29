#include "CursorPosition.h"

#include "../../../window/Window.h"


pge::CursorPosition::CursorPosition(float px, float py, float sx, float sy, int pxx, int pxy) : position(glm::vec2(px, py)), screenSpace(glm::vec2(sx, sy)), pixels(glm::ivec2(pxx, pxy)) {}

pge::CursorPosition::CursorPosition(const glm::vec2 position, const glm::vec2 screenSpace, const glm::ivec2 pixels): position(position), screenSpace(screenSpace), pixels(pixels){}

pge::CursorPosition::CursorPosition(const glm::vec2 position, const Window* window) : CursorPosition(
	position.x, position.y,
	position.x / window->getAspectRatio(), position.y,
	(int)((position.x + window->getAspectRatio()) * .5f * window->getHeight()), (int)((position.y + 1) * .5f * window->getHeight())
) {}

pge::CursorPosition pge::CursorPosition::operator-(const CursorPosition& other) {
	return CursorPosition(position - other.position, screenSpace - other.screenSpace, pixels - other.pixels);
}