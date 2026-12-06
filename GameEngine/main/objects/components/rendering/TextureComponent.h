#pragma once

#include "ShaderRenderedComponent.h"

#include "../../../resources/shaders/ShaderLoader.h"
#include "../../../resources/textures/Texture2D.h"

namespace pge {
	class TextureComponent : public ShaderRenderedComponent {
	public:

		static inline glm::vec4 defaultColour = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		static inline RenderShaderPromise shader3D = ShaderLoader::createRenderShaderPromise(ResourceKey("3D/texture"), ResourceKey("vertex/3D"), ResourceKey("fragment/texture"));
		static inline RenderShaderPromise shader2D = ShaderLoader::createRenderShaderPromise(ResourceKey("2D/texture"), ResourceKey("vertex/2D"), ResourceKey("fragment/texture"));

		Texture2D* texture;
		Mesh* mesh;

		TextureComponent(GameObject& parent, Texture2D* texture, RenderShader* shader = shader2D.fetch(), Mesh* mesh = Mesh::cornerQuadMesh) : ShaderRenderedComponent(parent, shader), texture(texture), mesh(mesh) {}


		void setUniforms() override {
			ShaderRenderedComponent::setUniforms();
			getUniforms().setTextureUniform("tex", [this]() { return this->texture; });
		}

		std::vector<Mesh*> getMeshes() const override {
			return { mesh };
		}

		void render(Renderer* renderer, double tickDelta) {
			getShader()->setUp(getUniforms(), renderer);
			getShader()->draw(mesh, renderer->getRenderingManager());
		}
	};
}
