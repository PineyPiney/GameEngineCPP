#pragma once



#include "ResourceFactory.h"

#include "shaders/opengl/OpenglRenderShader.h"
#include "shaders/opengl/OpenglShaderModule.h"
#include "shaders/opengl/OpenglShaderParser.h"
#include "textures/opengl/OpenglTexture2D.h"

#include "../rendering/meshes/opengl/OpenglArrayMesh.h"
#include "../rendering/meshes/opengl/OpenglIndexedMesh.h"
#include "../util/extensions/string_extensions.h"
#include "../util/GLFunc.h"
#include "../util/GameEngineLogger.h"

namespace pge {
	class OpenglResourceFactory : public ResourceFactory {
	public:

		static inline GLuint createTexture(const TextureParameters& params) {
			GLuint ptr;
			glGenTextures(1, &ptr);
			glBindTexture(params.target, ptr);
			OpenglTexture::setParameters(params);

			return ptr;
		}

		static inline void writeTexture2D(void* data, int width, int height, const TextureFormat& dataFormat) {
			glTexImage2D(GL_TEXTURE_2D, 0, dataFormat.opengl, width, height, 0, dataFormat.openglLayout, dataFormat.pixelType.opengl, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}

		ShaderModule* createShaderModule(const std::string& name, const ShaderStage& stage) override;
		
		RenderShader* createRenderShader(const ResourceKey& id, const ResourceKey& vertex, const ResourceKey& fragment, const std::vector<ResourceKey>& optionalKeys, const RenderShaderParameters& parameters) override {
			return new OpenglRenderShader(id, vertex, fragment, optionalKeys, parameters);
		}

		RenderShader* createRenderShader(const ResourceKey& id, const ShaderModule* vertex, const ShaderModule* fragment, const std::vector<ShaderModule*>& stages, const RenderShaderParameters& parameters) override {
			return new OpenglRenderShader(id, (OpenglShaderModule*) vertex, (OpenglShaderModule*) fragment, (const std::vector<OpenglShaderModule*>&) stages, parameters);
		}

		Texture2D* createTexture2D(const ResourceKey& id, int width, int height, const TextureFormat& format, void* data, const TextureParameters& parameters) override {
			GLuint ptr = createTexture(parameters);
			writeTexture2D(data, width, height, format);
			return new OpenglTexture2D(id, ptr, parameters.target, 0);
		}

		void updateShaderModule(ShaderModule* module, const std::string& code) override;
		void updateRenderShader(RenderShader* shader) override;

		OpenglArrayMesh* createArrayMesh(const std::string& name, const std::vector<VertexBufferData>& buffers) override {
			return new OpenglArrayMesh(buffers);
		}
		OpenglIndexedMesh* createIndexedMesh(const std::string& name, const std::vector<VertexBufferData>& buffers, const void* indices, int numIndices) override {
			return new OpenglIndexedMesh(buffers, indices, numIndices);
		}

		static void checkCompileErrors(int shader, const ShaderStage* stage, const std::string& shaderName);

	private:
		inline static bool warnedTess = false, warnedCompute = false;
		OpenglShaderParser parser;
	};

	ShaderModule* OpenglResourceFactory::createShaderModule(const std::string& name, const ShaderStage& stage)  {
		if ((stage == ShaderStage::TESS_CTRL || stage == ShaderStage::TESS_EVAL) && !versionAtLeast(4, 1)) {
			if (!warnedTess) {
				GameEngineLogger::warn(
					"Tried to create Tesselation Shader, which requires OpenGL 4.1 or higher, but created OpenGL Instance is version " +
					std::to_string(majorVersion()) + "." + std::to_string(minorVersion())
				);
				warnedTess = true;
			}
			return NULL;
		}

		if (stage == ShaderStage::COMPUTE && !versionAtLeast(4, 3)) {
			if (!warnedCompute) {
				GameEngineLogger::warn(
					"Tried to create Compute Shader, which requires OpenGL 4.3 or higher, but created OpenGL Instance is version " +
					std::to_string(majorVersion()) + "." + std::to_string(minorVersion())
				);
				warnedCompute = true;
			}
			return NULL;
		}

		OpenglShaderModule* module = new OpenglShaderModule(name, stage);
		return module;
	}

	void OpenglResourceFactory::updateShaderModule(ShaderModule* module, const std::string& code) {
		std::string openglCode = ShaderLoader::addMacro(code, "OPENGL");
		pgeutil::replaceAll(openglCode, "gl_VertexIndex", "gl_VertexID");
		pgeutil::replaceAll(openglCode, "gl_InstanceIndex", "gl_InstanceID");

		parser.parse(code);
		module->loadCode(openglCode, parser);
	}

	void OpenglResourceFactory::checkCompileErrors(int shader, const ShaderStage* stage, const std::string& shaderName) {
		int success;
		if (stage) {
			auto type = stage->getName();
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetShaderInfoLog(shader, 512, NULL, infoLog);
				GameEngineLogger::warn("Could not compile " + type + " shader " + shaderName + "\n" + infoLog);
			}
		}
		else {
			glGetProgramiv(shader, GL_LINK_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetProgramInfoLog(shader, 512, NULL, infoLog);
				GameEngineLogger::warn("Could not link shaders " + shaderName + "\n" + infoLog);
			}
		}
	}

	void OpenglResourceFactory::updateRenderShader(RenderShader* shader) {
		shader->reload();
	}
}
