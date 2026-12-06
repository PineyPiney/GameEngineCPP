#pragma once

#include "OpenglShaderModule.h"
#include "../Shader.h"
#include "../../textures/opengl/OpenglTexture.h"

namespace pge {
	class OpenglShader : public Deletable {

	protected:
		GLuint program;
		std::map<std::string, int> textureBindings;

		void attachStage(const OpenglShaderModule* module) {
			glAttachShader(program, module->handle);
		}

	public:

		OpenglShader(GLuint program) : program(program) {
		
		}

		GLuint getProgram() const { return program; }

		void setOpenglBool(const std::string& name, bool value);
		void setOpenglBools(const std::string& name, bool* values, int count);

		void setOpenglInt(const std::string& name, int value);
		void setOpenglInts(const std::string& name, int* values, int count);

		void setOpenglUInt(const std::string& name, unsigned int value);
		void setOpenglUInts(const std::string& name, unsigned int* values, int count);

		void setOpenglFloat(const std::string& name, float value);
		void setOpenglFloats(const std::string& name, float* values, int count);

		void setOpenglDouble(const std::string& name, double value);
		void setOpenglDoubles(const std::string& name, double* values, int count);

		void setOpenglVec2(const std::string& name, float x, float y);
		void setOpenglVec2i(const std::string& name, int x, int y);

		void setOpenglVec3(const std::string& name, float x, float y, float z);
		void setOpenglVec3i(const std::string& name, int x, int y, int z);

		void setOpenglVec4(const std::string& name, float x, float y, float z, float w);
		void setOpenglVec4i(const std::string& name, int x, int y, int z, int w);

		void setOpenglVec2s(const std::string& name, glm::vec2* values, int count);
		void setOpenglVec2is(const std::string& name, glm::ivec2* values, int count);
		void setOpenglVec3s(const std::string& name, glm::vec3* values, int count);
		void setOpenglVec3is(const std::string& name, glm::ivec3* values, int count);
		void setOpenglVec4s(const std::string& name, glm::vec4* values, int count);
		void setOpenglVec4is(const std::string& name, glm::ivec4* values, int count);

		void setOpenglVec2s(const std::string& name, std::vector<glm::vec2>& values);
		void setOpenglVec2is(const std::string& name, std::vector<glm::ivec2>& values);
		void setOpenglVec3s(const std::string& name, std::vector<glm::vec2>& values);
		void setOpenglVec3is(const std::string& name, std::vector<glm::ivec2>& values);
		void setOpenglVec4s(const std::string& name, std::vector<glm::vec2>& values);
		void setOpenglVec4is(const std::string& name, std::vector<glm::ivec2>& values);

		void setOpenglMat4(const std::string& name, glm::mat4& value);
		void setOpenglMat4s(const std::string& name, glm::mat4* value, int count);

		void setOpenglTexture(const std::string& name, OpenglTexture* texture) {
			if (!textureBindings.contains(name)) return;
			int binding = textureBindings[name];
			setOpenglInt(name, binding);
			texture->bind(binding);
			int width = texture->parameter(GL_TEXTURE_WIDTH);
		}
		void setOpenglTexture(int binding, OpenglTexture* texture) {
			texture->bind(binding);
		}

		glm::vec4 getOpenglVec4(const std::string& name) const;

		glm::mat4 getOpenglMat4(const std::string& name) const;

		/*
		SSBO stuff goes here"
		*/

		void mapTextureBindings(const std::vector<const ShaderModule*>& modules) {
			int i = 0;
			for (auto module : modules) {
				for (auto& [name, type] : module->getUniforms()) {
					if (textureBindings.contains(name)) continue;
					if (std::regex_match(type, DataType::Sampler::regex) || std::regex_match(type, DataType::Image::regex)) {
						textureBindings[name] = i++;
					}
				}
			}
		}

		Uniforms compileOpenglUniforms(const std::vector<const ShaderModule*>&) const;
		int getVar(const std::string& name) const;

		template<typename N>
		void set1(const std::string& name, N v, std::function<void(int, N)> func);

		template<typename N>
		void set1v(const std::string& name, N* v, int count, std::function<void(int, int, N*)> func);

		template<typename N>
		void set2(const std::string& name, N x, N y, std::function<void(int, N, N)> func);

		template<typename N>
		void set3(const std::string& name, N x, N y, N z, std::function<void(int, N, N, N)> func);

		template<typename N>
		glm::vec<4, N, glm::defaultp> get4(const std::string& name, std::function<void(unsigned int, int, N*)> func) const;

		template<typename N>
		void set4(const std::string& name, N x, N y, N z, N w, std::function<void(int, N, N, N, N)> func);

		void setMatrix(const std::string& name, float* v, int count, std::function<void(int, int, GLboolean, float*)> func);

		void getFN(const std::string& name, float* dst, int num) const;

		void checkCompileErrors(const std::string& name) const {
			int success;
			glGetProgramiv(program, GL_LINK_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetProgramInfoLog(program, 512, NULL, infoLog);
				GameEngineLogger::warn("Could not link shader " + name + "\n" + infoLog);
			}
		}

		void del();
	};
}