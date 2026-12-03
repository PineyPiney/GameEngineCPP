#pragma once

#include "opengl_rendering.h"
#include "../PresentingManager.h"
#include "../meshes/opengl/OpenglIndexedMesh.h"
#include "../../resources/shaders/opengl/OpenglShader.h"
#include "../../window/Window.h"

namespace pge {
	class OpenglPresentingManager : public PresentingManager {
	private:
		Window* window;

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


		void draw(int count, InputTopology& drawMode, int firstVertex) override {
			glDrawArrays(drawMode.getOpengl(), firstVertex, count);
		}

		void drawIndexed(int count, const InputTopology& drawMode, int firstIndex) override {
			glDrawElements(drawMode.getOpengl(), count, GL_UNSIGNED_INT, (void*)firstIndex);
		}


		void updateGui(glm::mat4& mat, float aspectRatio) { opengl_updateGui(mat, aspectRatio); }

		void del() override {

		}
	};
}