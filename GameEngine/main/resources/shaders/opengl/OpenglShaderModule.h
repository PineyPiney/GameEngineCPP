#pragma once

#include <map>
#include <glad/glad.h>

#include "OpenglShaderParser.h"
#include "../ShaderModule.h"
#include "../../../util/GameEngineLogger.h"

namespace pge {
	class OpenglShaderModule : public ShaderModule {

	private:
		string_map uniforms;
		std::map<string, int> ssbos;

	public:

		const string id;
		const ShaderStage& stage;
		const GLuint handle;

		OpenglShaderModule(const string& id, const ShaderStage& stage) : id(id), stage(stage), handle(glCreateShader(stage.getOpengl())) {}

		const string& getName() const override { return id; }
		const ShaderStage& getStage() const override { return stage; }
		const string_map& getUniforms() const override { return uniforms; }
		const std::map<string, int>& getSsbos() const { return ssbos; }

		void checkCompileErrors() {
			int success;
			auto type = stage.getName();
			glGetShaderiv(handle, GL_COMPILE_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetShaderInfoLog(handle, 512, NULL, infoLog);
				GameEngineLogger::warn("Could not compile " + type + " shader " + id + "\n" + infoLog);
			}
		}

		void uploadCode(const char* code) {
			glShaderSource(handle, 1, &code, NULL);
			glCompileShader(handle);
			checkCompileErrors();
		}

		void loadCode(const std::string& code, ShaderParser& parser) override {
			uploadCode(code.c_str());
			OpenglShaderParser& opengl = (OpenglShaderParser&)parser;
			uniforms.clear();
			uniforms.insert(opengl.uniforms.begin(), opengl.uniforms.end());
			ssbos.clear();
			ssbos.insert(opengl.ssbos.begin(), opengl.ssbos.end());
		}

		void del() override {
			glDeleteShader(handle);
		}

	};
}

