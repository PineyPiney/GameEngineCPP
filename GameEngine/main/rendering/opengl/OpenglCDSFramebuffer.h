#pragma once

#include "OpenglFramebuffer.h"
#include "../../resources/OpenglResourceFactory.h"

namespace pge {
	class OpenglCDSFramebuffer : public OpenglFramebuffer {

		TextureParameters params;
		OpenglTexture2D* colour;
		OpenglTexture2D* depth;
		int width, height;

	public:

		OpenglCDSFramebuffer(int width, int height, const TextureFormat& colourFormat = TextureFormat::RGBA8, const TextureFormat& depthFormat = TextureFormat::DEPTH24_STENCIL8): width(width), height(height) {
			params.mipMapRange = { 0, 0 };
			GLuint p = OpenglResourceFactory::createTexture(params);
			OpenglResourceFactory::writeTexture2D(NULL, width, height, colourFormat);
			colour = new OpenglTexture2D(ResourceKey("Framebuffer Colour Texture"), p, GL_TEXTURE_2D, 0);

			p = OpenglResourceFactory::createTexture(params);
			OpenglResourceFactory::writeTexture2D(NULL, width, height, depthFormat);
			depth = new OpenglTexture2D(ResourceKey("Framebuffer Depth Texture"), p, GL_TEXTURE_2D, 0);
		}

		void generate() {
			bind();
			colour->setSize(width, height);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colour->getPtr(), 0);

			depth->setSize(width, height);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth->getPtr(), 0);

			int w = depth->getWidth();
			auto& format = depth->getFormat();

			GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
			if (status != GL_FRAMEBUFFER_COMPLETE) GameEngineLogger::error("OpenGL Framebuffer colour not be completed, status was " + std::to_string(status));
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}

		void init() override {
			generate();
		}

		int getWidth() override { return width; }
		int getHeight() override { return height; }
		OpenglTexture2D* getColour() override { return colour; }
		OpenglTexture2D* getDepth() override { return depth; }

		void setSize(int width, int height) override {
			if (width && height && (width != this->width || height != this->height)) {
				this->width = width;
				this->height = height;
				generate();
			}
		}

		void del() override {
			glDeleteFramebuffers(1, &FBO);
			colour->del();
			depth->del();
			delete colour, depth;
		}
	};
}
