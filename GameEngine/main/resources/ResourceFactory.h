#pragma once


#include "shaders/RenderShader.h"
#include "textures/Texture2D.h"
#include "textures/parameters/TextureParameters.h"

#include "../rendering/meshes/VertexBuffer.h"
#include "../util/ResourceKey.h"

namespace pge {

	class ResourcesLoader;
	class Mesh;

	class ResourceFactory {
		
	public:
		virtual ShaderModule* createShaderModule(const std::string& name, const ShaderStage& stage) = 0;
		virtual RenderShader* createRenderShader(const ResourceKey& id, const ResourceKey& vertex, const ResourceKey& fragment, const std::vector<ResourceKey>& optionalKeys, const RenderShaderParameters& parameters) = 0;
		virtual RenderShader* createRenderShader(const ResourceKey& id, const ShaderModule* vertex, const ShaderModule* fragment, const std::vector<ShaderModule*>& stages, const RenderShaderParameters& parameters) = 0;

		virtual Texture2D* createTexture2D(const ResourceKey& id, int width, int height, const TextureFormat& format, void* data, const TextureParameters& parameters) = 0;

		virtual void updateShaderModule(ShaderModule* module, const std::string& code) = 0;
		virtual void updateRenderShader(RenderShader* shader) { shader->reload(); }

		virtual Mesh* createArrayMesh(const std::string& name, const std::vector<VertexBufferData>& buffers) = 0;
		virtual Mesh* createIndexedMesh(const std::string& name, const std::vector<VertexBufferData>& buffers, const void* indices, int numIndices) = 0;

		static ResourceFactory* getInstance();
	};
}
