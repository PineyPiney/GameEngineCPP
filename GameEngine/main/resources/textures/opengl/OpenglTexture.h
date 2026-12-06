#pragma once

#include <glad/glad.h>

#include "../TextureFormat.h"
#include "../parameters/TextureParameters.h"

namespace pge {
	class OpenglTexture {
	protected:
		GLuint ptr;
		int target;
		int binding;

	public:

		OpenglTexture(GLuint ptr, int target, int binding) : ptr(ptr), target(target), binding(binding) {}

		void bind() const {
			glActiveTexture(GL_TEXTURE0 + binding);
			glBindTexture(target, ptr);
		}

		void bind(int binding) const {
			glActiveTexture(GL_TEXTURE0 + binding);
			glBindTexture(target, ptr);
		}

		void unbind() const {
			glActiveTexture(GL_TEXTURE0 + binding);
			glBindTexture(target, 0);
		}

		int parameter(int param) const {
			int value;
			glGetTexLevelParameteriv(target, 0, param, &value);
			return value;
		}

		GLuint getPtr() const { return ptr; }

		static inline void setParameters(const TextureParameters& params) {
			glTexParameteri(params.target, GL_TEXTURE_WRAP_S, params.wrapS->opengl);
			glTexParameteri(params.target, GL_TEXTURE_WRAP_T, params.wrapT->opengl);
			glTexParameteri(params.target, GL_TEXTURE_WRAP_R, params.wrapR->opengl);
			glTexParameteri(params.target, GL_TEXTURE_MIN_FILTER, params.minFilter->opengl);
			glTexParameteri(params.target, GL_TEXTURE_MAG_FILTER, params.magFilter->opengl);
			glTexParameteri(params.target, GL_TEXTURE_BASE_LEVEL, params.mipMapRange.first);
			glTexParameteri(params.target, GL_TEXTURE_MAX_LEVEL, params.mipMapRange.second);
		}

	protected:

		void* opengl_getData(const TextureFormat& format) const {
			bind();
			size_t size = parameter(GL_TEXTURE_WIDTH) * parameter(GL_TEXTURE_HEIGHT) * parameter(GL_TEXTURE_DEPTH) * format.pixelSize;
			void* data = malloc(size);
			glFinish();
			glGetTexImage(target, 0, format.openglLayout, format.pixelType.opengl, data);
			return data;
		}
	};
}
