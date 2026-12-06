#pragma once

#include "OpenglShader.h"

#include "../RenderShader.h"

#include "../../../util/extensions/vector_extesions.h"

namespace pge {
	class OpenglRenderShader : public RenderShader, public OpenglShader {

	private:

		const ResourceKey vertexKey;
		const ResourceKey fragmentKey;
		const std::vector<ResourceKey> optionalKeys;

		const OpenglShaderModule* vertex;
		const OpenglShaderModule* fragment;
		std::vector<OpenglShaderModule*> stages;

	public:

		OpenglRenderShader(const ResourceKey& id, const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::vector<ResourceKey>& optionalKeys, const RenderShaderParameters& parameters) :
			OpenglShader(glCreateProgram()),
			RenderShader(id, parameters), vertexKey(vertexKey), fragmentKey(fragmentKey), optionalKeys(optionalKeys) {
		}

		OpenglRenderShader(const ResourceKey& id, const OpenglShaderModule* vertex, const OpenglShaderModule* fragment, const std::vector<OpenglShaderModule*>& stages, const RenderShaderParameters& parameters) :
			OpenglShader(glCreateProgram()),
			RenderShader(id, parameters), vertex(vertex), fragment(fragment), stages(stages), vertexKey(ResourceKey(vertex->getName())), fragmentKey(ResourceKey(vertex->getName())), optionalKeys(pgeutil::map<OpenglShaderModule*, ResourceKey>(stages, [](const OpenglShaderModule* stage) { return ResourceKey(stage->getName()); })) {
			mapTextureBindings(getAllModules());
		}

		const ShaderModule* getVertex() const override { return vertex; }
		const ShaderModule* getFragment() const override { return fragment; }
		const ShaderModule** getStages() const override { return (const ShaderModule**) &stages; }
		int getNumStages() const override { return (int) stages.size(); }

		void use(RenderingManager* api) const override {
			glUseProgram(program);
		}

		void reload() override {
			if (!vertex) {
				vertex = (const OpenglShaderModule*)ShaderLoader::INSTANCE.getModule(vertexKey);
				attachStage(vertex);
			}
			if (!fragment) {
				fragment = (const OpenglShaderModule*)ShaderLoader::INSTANCE.getModule(fragmentKey);
				attachStage(fragment);
			}
			if (!vertex || !fragment) return;
			
			glLinkProgram(program);
			checkCompileErrors(id.key);
			mapTextureBindings(getAllModules());
			updateMasks();
		}

		void setParameters() const {
			const RenderShaderParameters& params = getParameters();
			glPolygonMode(GL_FRONT_AND_BACK, params.fillMode.opengl);

			if (params.cullMode == CullMode::NONE) glDisable(GL_CULL_FACE);
			else {
				glEnable(GL_CULL_FACE);
				glCullFace(params.cullMode.opengl);
			}

			if (params.depthOp) {
				glEnable(GL_DEPTH_TEST);
				glDepthFunc(params.depthOp->opengl);
			}
			else glDisable(GL_DEPTH_TEST);

			if (params.blend) {
				glEnable(GL_BLEND);
				auto& [src, dst, op] = params.blending;

				if (params.blending.factorsAreSame()) glBlendFunc(src.rgb.opengl, dst.rgb.opengl);
				else glBlendFuncSeparate(src.rgb.opengl, dst.rgb.opengl, src.alpha.opengl, dst.alpha.opengl);

				if (params.blending.opsAreSame()) glBlendEquation(op.rgb.opengl);
				else glBlendEquationSeparate(op.rgb.opengl, op.alpha.opengl);
			}
			else glDisable(GL_BLEND);

			if (params.tesselation > 0) glPatchParameteri(GL_PATCH_VERTICES, params.tesselation);

			if (params.multisampling > 0) glEnable(GL_MULTISAMPLE); 
			else glDisable(GL_MULTISAMPLE);
		}

		void draw(Mesh* mesh, RenderingManager* api) const override {
			setParameters();
			mesh->bindAndDraw(api, this);
		}

		void setBool(const std::string& name, bool value) { setOpenglBool(name, value); }
		void setBools(const std::string& name, bool* values, int count) { setOpenglBools(name, values, count); }

		void setInt(const std::string& name, int value) { setOpenglInt(name, value); }
		void setInts(const std::string& name, int* values, int count) { setOpenglInts(name, values, count); }

		void setUInt(const std::string& name, unsigned int value) { setOpenglUInt(name, value); }
		void setUInts(const std::string& name, unsigned int* values, int count) { setOpenglUInts(name, values, count); }

		void setFloat(const std::string& name, float value) { setOpenglFloat(name, value); }
		void setFloats(const std::string& name, float* values, int count) { setOpenglFloats(name, values, count); }

		void setDouble(const std::string& name, double value) { setOpenglDouble(name, value); }
		void setDoubles(const std::string& name, double* values, int count) { setOpenglDoubles(name, values, count); }

		void setVec2(const std::string& name, float x, float y) { setOpenglVec2(name, x, y); }
		void setVec2i(const std::string& name, int x, int y) { setOpenglVec2i(name, x, y); }

		void setVec3(const std::string& name, float x, float y, float z) { setOpenglVec3(name, x, y, z); }
		void setVec3i(const std::string& name, int x, int y, int z) { setOpenglVec3i(name, x, y, z); }

		void setVec4(const std::string& name, float x, float y, float z, float w) { setOpenglVec4(name, x, y, z, w); }
		void setVec4i(const std::string& name, int x, int y, int z, int w) { setOpenglVec4i(name, x, y, z, w); }

		void setVec2s(const std::string& name, glm::vec2* values, int count) { setOpenglVec2s(name, values, count); }
		void setVec2is(const std::string& name, glm::ivec2* values, int count) { setOpenglVec2is(name, values, count); }
		void setVec3s(const std::string& name, glm::vec3* values, int count) { setOpenglVec3s(name, values, count); }
		void setVec3is(const std::string& name, glm::ivec3* values, int count) { setOpenglVec3is(name, values, count); }
		void setVec4s(const std::string& name, glm::vec4* values, int count) { setOpenglVec4s(name, values, count); }
		void setVec4is(const std::string& name, glm::ivec4* values, int count) { setOpenglVec4is(name, values, count); }

		void setVec2s(const std::string& name, std::vector<glm::vec2>& values) { setOpenglVec2s(name, values); }
		void setVec2is(const std::string& name, std::vector<glm::ivec2>& values) { setOpenglVec2is(name, values); }
		void setVec3s(const std::string& name, std::vector<glm::vec2>& values) { setOpenglVec3s(name, values); }
		void setVec3is(const std::string& name, std::vector<glm::ivec2>& values) { setOpenglVec3is(name, values); }
		void setVec4s(const std::string& name, std::vector<glm::vec2>& values) { setOpenglVec4s(name, values); }
		void setVec4is(const std::string& name, std::vector<glm::ivec2>& values) { setOpenglVec4is(name, values); }

		void setMat4(const std::string& name, glm::mat4& value) { setOpenglMat4(name, value); }
		void setMat4s(const std::string& name, glm::mat4* value, int count) { setOpenglMat4s(name, value, count); }


		void setTexture(const std::string& name, Texture* texture) override { setOpenglTexture(name, dynamic_cast<OpenglTexture*>(texture)); }
		void setTexture(int binding, Texture* texture) override { setOpenglTexture(binding, (OpenglTexture*)texture); }

		glm::vec4 getVec4(const std::string& name) const override { return getOpenglVec4(name); }
		glm::mat4 getMat4(const std::string& name) const override { return getOpenglMat4(name); }

		/*
		SSBO stuff goes here
		*/

		Uniforms compileUniforms() const { return compileOpenglUniforms(getAllModules()); }

		void del() override {
			OpenglShader::del();
		}
	};
}