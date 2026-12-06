#pragma once

#include "../Framebuffer.h"
#include "../RenderingManager.h"
#include "../meshes/opengl/OpenglMesh.h"
#include "../../resources/textures/opengl/OpenglTexture2D.h"
#include "../../resources/shaders/ShaderLoader.h"

namespace pge {
	class OpenglFramebuffer : public Framebuffer {

	protected:
		GLuint FBO;

	public:
		OpenglFramebuffer() {
			glGenFramebuffers(1, &FBO);
		}

		virtual OpenglTexture2D* getColour() override = 0;
		virtual OpenglTexture2D* getDepth() override = 0;

		void bind() {
			glBindFramebuffer(GL_FRAMEBUFFER, FBO);
		}

		static inline RenderShaderPromise screenShader = ShaderLoader::createRenderShaderPromise(ResourceKey("screenShader"), ResourceKey("vertex/framebuffer"), ResourceKey("fragment/framebuffer"));
	};
}