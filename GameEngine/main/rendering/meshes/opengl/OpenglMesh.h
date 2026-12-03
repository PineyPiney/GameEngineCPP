#pragma once

#include <glad/glad.h>

#include "OpenglVertexBuffer.h"
#include "../Mesh.h"

namespace pge {
	class OpenglMesh : public Mesh {
	protected:
		GLuint VAO;
			
	public:
		OpenglMesh() {
			glGenVertexArrays(1, &VAO);
		}

		GLuint getVAO() const { return VAO; }

		void setBufferData(const std::vector<VertexBufferData>& buffers) {
			int index = 0;
			for (int i = 0; i < buffers.size(); i++) {
				auto& data = buffers[i];
				OpenglVertexBuffer* buffer = new OpenglVertexBuffer(data.getStride(), data.attributes);
				buffer->setData(data, index);
				this->buffers.push_back(buffer);
			}
		}

		void del() override {
			glDeleteVertexArrays(1, &VAO);
			for (auto buffer : buffers) {
				buffer->del();
				delete buffer;
			}
		}
	};
}