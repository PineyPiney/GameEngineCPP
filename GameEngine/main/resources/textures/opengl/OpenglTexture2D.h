#pragma once

#include "OpenglTexture.h"
#include "../Texture2D.h"

namespace pge {
	class OpenglTexture2D : public Texture2D, public OpenglTexture {
		const ResourceKey id;

	public:
		OpenglTexture2D(const ResourceKey& id, GLuint ptr, int target, int binding) : OpenglTexture(ptr, target, binding), id(id) {}

		const ResourceKey& getId() const override { return id; }

		int getWidth() const override { bind(); return parameter(GL_TEXTURE_WIDTH); }
		int getHeight() const override { bind(); return parameter(GL_TEXTURE_HEIGHT); }
		int getDepth() const override { bind(); return parameter(GL_TEXTURE_DEPTH); }
		int getInternalFormat() const { bind(); return parameter(GL_TEXTURE_INTERNAL_FORMAT); }
		const TextureFormat& getFormat() const override { 
			const TextureFormat* ptr = TextureFormat::fromGlConst(getInternalFormat()); 
			return ptr ? *ptr : TextureFormat::RGBA8;
		}

		void* getData(const TextureFormat& format) const override {
			return opengl_getData(format);
		}

		void clear() override {
			bind();
			glTexImage2D(target, 0, getInternalFormat(), getWidth(), getHeight(), 0, getFormat().openglLayout, getFormat().pixelType.opengl, NULL);
		}

		void setSize(const glm::ivec2& size, const TextureParameters& params = TextureParameters()) {
			bind();
			setParameters(params);
			glTexImage2D(target, 0, getInternalFormat(), size.x, size.y, 0, getFormat().openglLayout, getFormat().pixelType.opengl, NULL);
		}

		void setSize(int width, int height, const TextureParameters& params = TextureParameters()) {
			bind();
			setParameters(params);
			glTexImage2D(target, 0, getInternalFormat(), width, height, 0, getFormat().openglLayout, getFormat().pixelType.opengl, NULL);
		}

		void setSamples(int samples, bool fixedSample = true) override {
			glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, ptr);
			glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, getFormat().opengl, getWidth(), getHeight(), fixedSample);
		}

		void del() override {
			unbind();
			glDeleteTextures(1, &ptr);
		}
	};
}
