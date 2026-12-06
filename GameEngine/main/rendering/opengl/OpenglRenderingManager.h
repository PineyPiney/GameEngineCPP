#pragma once

#include <glad/glad.h>

#include "opengl_rendering.h"
#include "../RenderingManager.h"
#include "../meshes/opengl/OpenglIndexedMesh.h"
#include "../../resources/shaders/opengl/OpenglShader.h"

namespace pge {
	class OpenglRenderingManager : public RenderingManager {

		void bindShader(Shader* shader) override {
			glUseProgram(((OpenglShader*)shader)->getProgram());
		}


		void bindVertices(Mesh* mesh) override {
			glBindVertexArray(((OpenglMesh*)mesh)->getVAO());
		}
		void bindIndices(Mesh* mesh) override {
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ((OpenglIndexedMesh*)mesh)->getEBO());
		}

		void bindFramebuffer(Framebuffer* framebuffer, const Viewport& viewport, const glm::vec4& colour = glm::vec4(0.0f), float depth = 0.0f, int stencil = 0) override {
			opengl_bindFramebuffer(dynamic_cast<OpenglFramebuffer*>(framebuffer), viewport, colour, depth, stencil);
		}
		void endFramebuffer(Framebuffer* framebuffer) override { glBindFramebuffer(GL_FRAMEBUFFER, 0); }

		void draw(int count, InputTopology& drawMode, int firstVertex) override {
			glDrawArrays(drawMode.getOpengl(), firstVertex, count);
		}

		void drawIndexed(int count, const InputTopology& drawMode, int firstIndex) override {
			glDrawElements(drawMode.getOpengl(), count, GL_UNSIGNED_INT, (void*) firstIndex);
		}

		void updateGui(glm::mat4& mat, float aspectRatio) { opengl_updateGui(mat, aspectRatio); }

		Framebuffer* createFramebuffer(int width, int height, const TextureFormat& colourFormat, const TextureFormat& depthFormat) override {
			return opengl_createFramebuffer(width, height, colourFormat, depthFormat);
		}

		void del() override {

		}
	};
}
