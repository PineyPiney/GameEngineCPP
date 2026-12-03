#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace pge {
	void opengl_updateGui(glm::mat4& mat, float aspectRatio) {
		mat = glm::ortho(-aspectRatio, aspectRatio, -1.0f, 1.0f);
	}
}
