#pragma once

#include "shaders/RenderShader.h"
#include "shaders/ShaderModule.h"
#include "shaders/ShaderStage.h"

namespace pge {

	class ResourcesLoader;

	class ResourceFactory {
		
	public:
		virtual ShaderModule* createShaderModule(const std::string& name, const ShaderStage& stage) = 0;
		virtual RenderShader* createRenderShader(const ResourceKey& id, const ResourceKey& vertex, const ResourceKey& fragment, const std::vector<ResourceKey>& optionalKeys, const RenderShaderParameters& parameters) = 0;
		virtual RenderShader* createRenderShader(const ResourceKey& id, const ShaderModule* vertex, const ShaderModule* fragment, const std::vector<ShaderModule*>& stages, const RenderShaderParameters& parameters) = 0;

		virtual void updateShaderModule(ShaderModule* module, const std::string& code) = 0;
		virtual void updateRenderShader(RenderShader* shader) { shader->reload(); }

		static ResourceFactory* getInstance();
	};
}
