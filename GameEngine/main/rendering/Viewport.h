#pragma once

#include <glm/vec2.hpp>

namespace pge {
	struct Viewport {
		glm::ivec2 bl;
		glm::ivec2 tr;
		glm::ivec2 size;
		float aspectRatio;
		float inverseAspectRatio;

		Viewport(const glm::ivec2& bl, const glm::ivec2& tr): bl(bl), tr(tr), size(tr - bl), aspectRatio(((float) size.x) / size.y), inverseAspectRatio(1.0f / aspectRatio){}
	};
}
