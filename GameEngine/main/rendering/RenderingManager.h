#pragma once

#include <glm/glm.hpp>

#include "Framebuffer.h"
#include "Viewport.h"
#include "../objects/Deletable.h"
#include "../resources/shaders/parameters/InputTopology.h"

namespace pge {

	class Shader;
	class Mesh;

	class RenderingManager : public Deletable {
	public:

		virtual void bindShader(Shader* shader) = 0;
		virtual void bindVertices(Mesh* mesh) = 0;
		virtual void bindIndices(Mesh* mesh) = 0;

		virtual void bindFramebuffer(Framebuffer* framebuffer, const Viewport& viewport, const glm::vec4& colour = glm::vec4(0.0f), float depth = 0.0f, int stencil = 0) = 0;
		virtual void endFramebuffer(Framebuffer* framebuffer) = 0;

		virtual void draw(int count, InputTopology& drawMode, int firstVertex = 0) = 0;
		virtual void drawIndexed(int count, const InputTopology& drawMode, int firstIndex = 0) = 0;



		virtual void updateGui(glm::mat4& mat, float aspectRatio) = 0;

		virtual Framebuffer* createFramebuffer(int width, int height, const TextureFormat& colourFormat = TextureFormat::RGBA8, const TextureFormat& depthFormat = TextureFormat::DEPTH24_STENCIL8) = 0;

		Framebuffer* createFramebuffer(const glm::ivec2& size, const TextureFormat& colourFormat = TextureFormat::RGBA8, const TextureFormat& depthFormat = TextureFormat::DEPTH24_STENCIL8) {
			return createFramebuffer(size.x, size.y, colourFormat, depthFormat);
		}
	};
}
