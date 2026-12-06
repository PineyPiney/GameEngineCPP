#pragma once

#include "opengl_rendering.h"
#include "OpenglFramebuffer.h"
#include "../PresentingManager.h"
#include "../meshes/opengl/OpenglIndexedMesh.h"
#include "../../resources/shaders/opengl/OpenglShader.h"
#include "../../window/Window.h"

namespace pge {
	class OpenglPresentingManager : public PresentingManager {
	private:
		Window* window;
		RenderShader* shader = OpenglFramebuffer::screenShader.fetch();
		Uniforms screenUniforms = shader->compileUniforms();

	public:

		OpenglPresentingManager(Window* window) : window(window) {}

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
			glDrawElements(drawMode.getOpengl(), count, GL_UNSIGNED_INT, (void*)firstIndex);
		}


		void updateGui(glm::mat4& mat, float aspectRatio) { opengl_updateGui(mat, aspectRatio); }

		Framebuffer* createFramebuffer(int width, int height, const TextureFormat& colourFormat, const TextureFormat& depthFormat) override {
			return opengl_createFramebuffer(width, height, colourFormat, depthFormat);
		}

		bool beginPresentation() {
			return !window->minimised();
		}

		void copyFramebuffer(Framebuffer* framebuffer, Window* window, Renderer* renderer) {
			glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
			glClear(GL_COLOR_BUFFER_BIT);

			drawFramebuffer(framebuffer, Mesh::screenQuadMesh, window, renderer);

		}

		void drawFramebuffer(Framebuffer* framebuffer, Mesh* mesh, Window* window, Renderer* renderer) {
			glm::ivec2 size = window->getFramebufferSize();
			glViewport(0, 0, size.x, size.y);
			shader->setUp(screenUniforms, renderer);
			dynamic_cast<OpenglFramebuffer*>(framebuffer)->getColour()->bind();
			shader->draw(mesh, renderer->getRenderingManager());

		}

		void del() override {

		}
	};
}