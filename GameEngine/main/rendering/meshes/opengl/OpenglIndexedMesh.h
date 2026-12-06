#pragma once

#include "OpenglMesh.h"

namespace pge {
	class OpenglIndexedMesh : public OpenglMesh {
	protected:
		GLuint EBO;
		int count;
	public:
		OpenglIndexedMesh(const std::vector<VertexBufferData>& buffers, const void* indices, int numIndices): OpenglMesh(), count(numIndices) {
			glBindVertexArray(VAO);
			glGenBuffers(1, &EBO);

			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * numIndices, indices, GL_STATIC_DRAW);

			setBufferData(buffers);

			glBindVertexArray(0);
			glBindBuffer(GL_ARRAY_BUFFER, 0);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		}

		GLuint getEBO() const { return EBO; }

		void bind(RenderingManager* api) const override {
			glBindVertexArray(VAO);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		}

		void draw(RenderingManager* api, const RenderShader* shader) const override {
			glDrawElements(shader->getParameters().topology.getOpengl(), count, GL_UNSIGNED_INT, (void*)0);
		}

		int getCount() const override { return count; }

		void del() override {
			OpenglMesh::del();
			glDeleteBuffers(1, &EBO);
		}
	};
}
