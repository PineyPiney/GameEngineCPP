#pragma once

#include "OpenglMesh.h"

namespace pge {
	class OpenglArrayMesh : public OpenglMesh {
	protected:
		int count;
	public:
		OpenglArrayMesh(const std::vector<VertexBufferData>& buffers) : OpenglMesh() {
			glBindVertexArray(VAO);

			setBufferData(buffers);

			count = buffers[0].dataSize / this->buffers[0]->stride;

			glBindVertexArray(0);
			glBindBuffer(GL_ARRAY_BUFFER, 0);
		}

		void bind(RenderingManager* api) const override {
			glBindVertexArray(VAO);
		}

		void draw(RenderingManager* api, const RenderShader* shader) const override {
			glDrawArrays(shader->getParameters().topology.getOpengl(), 0, count);
		}

		int getCount() const override { return count; }
	};
}
