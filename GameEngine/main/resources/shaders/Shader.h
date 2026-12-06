#pragma once

#include <string>
#include <vector>
#include <map>

#include <iostream>

#include <glad/glad.h>
#include <glm/glm.hpp>

#include "ShaderModule.h"
#include "uniforms/Uniforms.h"
#include "../../objects/Deletable.h"
#include "../../util/ResourceKey.h"

namespace pge {

	class RenderingManager;
	class Texture;

	class Shader : public Deletable {


	public:

		virtual void use(RenderingManager* api) const = 0;

		virtual void setUniforms(Uniforms& uniforms, Renderer* renderer) {
			if (uniforms.empty()) return;
			for (auto& u : uniforms) {
				u.apply(this, renderer);
			}
		}
		virtual void endUniforms(RenderingManager* api) {}
		virtual void setUp(Uniforms& uniforms, Renderer* renderer) {
			use(renderer->getRenderingManager());
			setUniforms(uniforms, renderer);
		}

		virtual std::vector<const ShaderModule*> getAllModules() const = 0;

		// Functions to set uniforms within shaders

		//virtual void setTexture()

		virtual void setBool(const std::string& name, bool value) = 0;
		virtual void setBools(const std::string& name, bool* values, int count) = 0;

		virtual void setInt(const std::string& name, int value) = 0;
		virtual void setInts(const std::string& name, int* values, int count) = 0;

		virtual void setUInt(const std::string& name, unsigned int value) = 0;
		virtual void setUInts(const std::string& name, unsigned int* values, int count) = 0;

		virtual void setFloat(const std::string& name, float value) = 0;
		virtual void setFloats(const std::string& name, float* values, int count) = 0;

		virtual void setDouble(const std::string& name, double value) = 0;
		virtual void setDoubles(const std::string& name, double* values, int count) = 0;

		template<typename N>
		void setVec2(const std::string& name, glm::vec<2, N, glm::qualifier::defaultp>& v);
		virtual void setVec2(const std::string& name, float x, float y) = 0;
		template<typename N>
		void setVec2i(const std::string& name, glm::vec<2, N, glm::qualifier::defaultp>& v);
		virtual void setVec2i(const std::string& name, int x, int y) = 0;

		template<typename N>
		void setVec3(const std::string& name, glm::vec<3, N, glm::qualifier::defaultp>& v);
		virtual void setVec3(const std::string& name, float x, float y, float z) = 0;
		template<typename N>
		void setVec3i(const std::string& name, glm::vec<3, N, glm::qualifier::defaultp>& v);
		virtual void setVec3i(const std::string& name, int x, int y, int z) = 0;

		virtual glm::vec4 getVec4(const std::string& name) const = 0;
		virtual glm::mat4 getMat4(const std::string& name) const = 0;

		virtual void setVec4(const std::string& name, float x, float y, float z, float w) = 0;
		template<typename N>
		void setVec4(const std::string& name, const glm::vec<4, N, glm::qualifier::defaultp>& v) {
			setVec4(name, v.x, v.y, v.z, v.w);
		}
		template<typename N>
		void setVec4i(const std::string& name, glm::vec<4, N, glm::qualifier::defaultp>& v);
		virtual void setVec4i(const std::string& name, int x, int y, int z, int w) = 0;

		virtual void setVec2s(const std::string& name, glm::vec2* values, int count) = 0;
		virtual void setVec2is(const std::string& name, glm::ivec2* values, int count) = 0;
		virtual void setVec3s(const std::string& name, glm::vec3* values, int count) = 0;
		virtual void setVec3is(const std::string& name, glm::ivec3* values, int count) = 0;
		virtual void setVec4s(const std::string& name, glm::vec4* values, int count) = 0;
		virtual void setVec4is(const std::string& name, glm::ivec4* values, int count) = 0;

		virtual void setVec2s(const std::string& name, std::vector<glm::vec2>& values) = 0;
		virtual void setVec2is(const std::string& name, std::vector<glm::ivec2>& values) = 0;
		virtual void setVec3s(const std::string& name, std::vector<glm::vec2>& values) = 0;
		virtual void setVec3is(const std::string& name, std::vector<glm::ivec2>& values) = 0;
		virtual void setVec4s(const std::string& name, std::vector<glm::vec2>& values) = 0;
		virtual void setVec4is(const std::string& name, std::vector<glm::ivec2>& values) = 0;

		virtual void setMat4(const std::string& name, glm::mat4& value) = 0;
		virtual void setMat4s(const std::string& name, glm::mat4* value, int count) = 0;

		virtual void setTexture(const std::string& name, Texture* texture) = 0;
		virtual void setTexture(int binding, Texture* texture) = 0;

		/*
		SSBO stuff goes here
		*/

		virtual Uniforms compileUniforms() const = 0;

		//virtual std::ostream& operator<<(std::ostream& str) = 0;
	};
}