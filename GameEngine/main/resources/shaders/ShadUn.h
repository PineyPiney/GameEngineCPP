#pragma once

#include <functional>

#include "uniforms/Uniforms.h"


namespace pge {
	template<typename S>
	class ShadUn {
	private:
		S* shader;
		Uniforms uniforms;
		std::function<void()> setUniforms;
		
	public:
		ShadUn(S* shader, std::function<void()> setUniforms) : shader(shader), uniforms(shader->compileUniforms()), setUniforms(setUniforms) {}

		S* getShader() const { return shader; }
		Uniforms& getUniforms() { return uniforms; }

		void setShader(S* shader) {
			if (this->shader != shader) {
				this->shader = shader;
				this->uniforms = shader->compileUniforms();
				setUniforms();
			}
		}
	};
}