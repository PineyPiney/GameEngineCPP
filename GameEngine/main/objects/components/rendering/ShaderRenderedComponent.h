#pragma once

#include <vector>

#include "RenderedComponent.h"
#include "../../../rendering/meshes/Mesh.h"
#include "../../../resources/shaders/RenderShader.h"
#include "../../../resources/shaders/ShadUn.h"
#include "../../../rendering/RendererI.h"

namespace pge {
	class ShaderRenderedComponent : public RenderedComponent {
	protected:
		ShadUn<RenderShader> shadun;

	public:

		ShaderRenderedComponent(GameObject& parent, RenderShader* shader);

		void init() override;

		RenderShader* getShader() const;
		void setShader(RenderShader* shader);

		Uniforms& getUniforms();

		virtual void setUniforms();
	};
}