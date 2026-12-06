#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "OpenglCDSFramebuffer.h"

namespace pge {

	void opengl_bindFramebuffer(OpenglFramebuffer* framebuffer, const Viewport& viewport, const glm::vec4& colour = glm::vec4(0.0f), float depth = 0.0f, int stencil = 0) {
		framebuffer->bind();

		glClearColor(colour.x, colour.y, colour.z, colour.w);
		glClearDepth(depth);
		glClearStencil(stencil);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		glViewport(viewport.bl.x, viewport.bl.t, viewport.size.x, viewport.size.y);
		glDisable(GL_SCISSOR_TEST);
	}

	void opengl_updateGui(glm::mat4& mat, float aspectRatio) {
		mat = glm::ortho(-aspectRatio, aspectRatio, -1.0f, 1.0f);
	}

	Framebuffer* opengl_createFramebuffer(int width, int height, const TextureFormat& colourFormat, const TextureFormat& depthFormat) {
		return new OpenglCDSFramebuffer(width, height, colourFormat, depthFormat);
	}
}
