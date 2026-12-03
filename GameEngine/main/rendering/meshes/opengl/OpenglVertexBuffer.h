#pragma once

#include <glad/glad.h>

#include "../VertexBuffer.h"

namespace pge {
	class OpenglVertexBuffer : public VertexBuffer {

	public:
		GLuint VBO;
		OpenglVertexBuffer(int stride, const offsets& attributes) : VertexBuffer(stride, attributes) {
			glGenBuffers(1, &VBO);
		}

		void setAttributes(int& index) const {
			for (auto& [attrib, step] : attributes) {
				glEnableVertexAttribArray(index);
				switch (attrib->getType()) {
				case GL_FLOAT: 
					glVertexAttribPointer(index, attrib->getSize(), GL_FLOAT, GL_FALSE, stride, (void*) step);
					break;
				case GL_INT:
				case GL_UNSIGNED_INT:
				case GL_UNSIGNED_BYTE:
					glVertexAttribIPointer(index, attrib->getSize(), attrib->getType(), stride, (void*) step);
				}

				index++;
			}
		}

		void* getData(int64_t* size) const override {
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glGetBufferParameteri64v(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, size);
			void* data = malloc(*size);
			glGetBufferSubData(GL_ARRAY_BUFFER, 0, *size, data);
			glBindBuffer(GL_ARRAY_BUFFER, 0);
			return data;
		}

		void setData(const VertexBufferData& data, int& index) const {
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, data.dataSize, data.data, GL_STATIC_DRAW);
			setAttributes(index);
		}

		void del() override {
			glDeleteBuffers(1, &VBO);
		}
	};
}
