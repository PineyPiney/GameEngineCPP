#pragma once

#include "ShaderRenderedComponent.h"
#include "../../util/shapes/SquareShape.h"

#include "../../../resources/shaders/ShaderLoader.h"

namespace pge {
	class ColourRendererComponent : public ShaderRenderedComponent {
	public:


		static inline glm::vec4 defaultColour = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		static inline RenderShaderPromise shader3D = ShaderLoader::createRenderShaderPromise(ResourceKey("3D/colour"), ResourceKey("vertex/3D"), ResourceKey("fragment/colour"));
		static inline RenderShaderPromise shader2D = ShaderLoader::createRenderShaderPromise(ResourceKey("2D/colour"), ResourceKey("vertex/2D"), ResourceKey("fragment/colour"));

		glm::vec4 colour;
		VertexShape& vShape;

		ColourRendererComponent(GameObject& parent, const glm::vec4& colour = glm::vec4(0, 0, 0, 1), RenderShader* const shader = shader2D.fetch(), VertexShape& vShape = SquareShape::getCenterSquareShape()) : ShaderRenderedComponent(parent, shader), colour(colour), vShape(vShape) {
			
		}

		ColourRendererComponent(const ColourRendererComponent& other) : ColourRendererComponent(other.getParent(), colour, getShader(), vShape) {}

		void setUniforms() override {
			ShaderRenderedComponent::setUniforms();
			getUniforms().setVec4Uniform("colour", [this]() { return &(this->colour); });
		}

		std::vector<Mesh*> getMeshes() const override {
			return {};
		}

		void render(RendererI* renderer, double tickDelta){
			getShader()->setUp(getUniforms(), renderer);
			auto model = getShader()->getMat4("model");
			auto proj = getShader()->getMat4("projection");
			vShape.bindAndDraw();
		}
	};
}