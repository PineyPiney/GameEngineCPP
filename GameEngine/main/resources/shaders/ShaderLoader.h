#pragma once

#include <set>
#include <optional>
#include <fstream>
#include <sstream>
#include <iostream>
#include <regex>

#include "SubShader.h"
#include "RenderShader.h"
#include "../ResourceFactory.h"
#include "../ResourcePromise.h"
#include "../../util/GameEngineLogger.h"
#include "../../util/DeletionQueue.h"
#include "../../util/ResourceKey.h"
#include "../../objects/Deletable.h"

namespace pge {

	class ResourcesLoader;

	class ShaderLoader : public Deletable {

	private:
		std::map<ResourceKey, ShaderModule*> shaderModuleMap = {};
		std::map<ResourceKey, RenderShader*> renderShaderMap = {};

		std::vector<RenderShaderPromise*> preloaded;

	public:

		static ShaderLoader INSTANCE;

		void loadShaders(std::set<std::string>& streams, ResourcesLoader* loader);

		void loadShaderModule(const std::string& fileName, std::istream& stream, ResourcesLoader* loader);

		void reloadAll() {
			for (auto& [key, shader] : renderShaderMap) {
				shader->reload();
			}

			ResourceFactory* factory = ResourceFactory::getInstance();
			if (factory) {
				for (int i = 0; i < preloaded.size();) {
					auto promise = preloaded[i];
					promise->loadResource(factory);
					RenderShader* shader = promise->fetch();
					if (shader) {
						DeletionQueue::getGlobal()->pushMalloced(shader);
						renderShaderMap[shader->id] = shader;
						preloaded.erase(preloaded.begin() + i);
					}
					else i++;
				}
			}
		}

		const ShaderModule* getModule(const ResourceKey& id) {
			return shaderModuleMap.contains(id) ? shaderModuleMap[id] : NULL;
		}

		//Shader getShader(pge::ResourceKey vertexKey, pge::ResourceKey fragmentKey, std::optional<pge::ResourceKey> geometryKey);

		RenderShader* createRenderShaderMethod(const ResourceKey& id, const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::vector<ResourceKey> optionalKeys = {}, const RenderShaderParameters& parameters = RenderShaderParameters(), DeletionQueue* deletionQueue = DeletionQueue::getGlobal()) {
			ResourceFactory* factory = ResourceFactory::getInstance();
			
			RenderShader* shader = factory->createRenderShader(id, vertexKey, fragmentKey, optionalKeys, parameters);
			shader->reload();
			if (!renderShaderMap.contains(id)) renderShaderMap[id] = shader;
			if (deletionQueue) deletionQueue->pushMalloced((Deletable*) shader);
			return shader;
		}

		static RenderShader* createRenderShader(const ResourceKey& id, const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::vector<ResourceKey> optionalKeys = {}, const RenderShaderParameters& parameters = RenderShaderParameters(), DeletionQueue* deletionQueue = DeletionQueue::getGlobal()) {
			return INSTANCE.createRenderShaderMethod(id, vertexKey, fragmentKey, optionalKeys, parameters, deletionQueue);
		}

		RenderShaderPromise createRenderShaderPromiseMethod(const ResourceKey& id, const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::vector<ResourceKey> optionalKeys = {}, const RenderShaderParameters& parameters = RenderShaderParameters(), DeletionQueue* deletionQueue = DeletionQueue::getGlobal()) {
			RenderShaderData data(id, vertexKey, fragmentKey, optionalKeys, parameters);
			RenderShaderPromise promise(data);
			preloaded.push_back(&promise);
			return promise;
		}

		static inline RenderShaderPromise createRenderShaderPromise(const ResourceKey& id, const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::vector<ResourceKey> optionalKeys = {}, const RenderShaderParameters& parameters = RenderShaderParameters(), DeletionQueue* deletionQueue = DeletionQueue::getGlobal()) {
			return INSTANCE.createRenderShaderPromiseMethod(id, vertexKey, fragmentKey, optionalKeys, parameters, deletionQueue);
		}

		pge::RenderShader* operator[](const ResourceKey& id);

		void del() override;

		static std::regex versionRegex;

		static std::string addMacro(std::string code, std::string name);

		static RenderShader* getShader(const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::optional<ResourceKey> geometryKey = {});

		static SubShader generateSubShader(std::string name, std::string code, GLenum type);

		static RenderShader* generateShader(std::string vName, const SubShader& vertexShader, std::string fName, const SubShader& fragmentShader);

		static int createShaderFromString(const char* code, GLenum shaderType, std::string shaderName);

		static std::map<std::string, std::string> compileUniforms(std::string code);

		static void checkCompileErrors(GLuint shader, GLenum shaderType, std::string shaderName);

	private:
		ShaderLoader();

		// This map stores the bytebuffer codes of each shader file
		std::map<ResourceKey, SubShader> shaderMap = {};

		void loadShader(std::string name, std::string bytes, GLenum type);
	};
}