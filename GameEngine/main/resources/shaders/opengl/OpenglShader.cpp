#pragma once

#include <set>
#include <glm/gtc/type_ptr.hpp>

#include "OpenglShader.h"
#include "../ShaderLoader.h"
#include "../uniforms/Uniform.h"
#include "../uniforms/UniformInclude.h"
#include "../../../util/maths/maths.h"
#include "../../../util/RandomHelper.h"

int pge::OpenglShader::getVar(const std::string& name) const {
	return glGetUniformLocation(program, name.c_str());
}

// Functions to set uniforms within OpenglShaders

template<typename E>
void set1(std::string name, E v, std::function<void(int, E)> func) {
	int varLocation = this->getOpenglVar(name);
	func(varLocation, v);
}

void pge::OpenglShader::setOpenglBool(const std::string& name, bool value) {
	set1<bool>(name, value, glUniform1i);
}
	
void pge::OpenglShader::setOpenglBools(const std::string& name, bool* values, int count) {
	set1v<int>(name, (int*) values, count, glUniform1iv);
}

void pge::OpenglShader::setOpenglInt(const std::string& name, int value) {
	set1<int>(name, value, glUniform1i);
}
void pge::OpenglShader::setOpenglInts(const std::string& name, int* values, int count) {
	set1v<int>(name, values, count, glUniform1iv);
}

void pge::OpenglShader::setOpenglUInt(const std::string& name, unsigned int value){
	set1<unsigned int>(name, value, glUniform1ui);
}
void pge::OpenglShader::setOpenglUInts(const std::string& name, unsigned int* values, int count){
	set1v<unsigned int>(name, values, count, glUniform1uiv);
}

void pge::OpenglShader::setOpenglFloat(const std::string& name, float value){
	set1<float>(name, value, glUniform1f);
}
void pge::OpenglShader::setOpenglFloats(const std::string& name, float* values, int count) {
	set1v<float>(name, values, count, glUniform1fv);
}

void pge::OpenglShader::setOpenglDouble(const std::string& name, double value) {
	set1<double>(name, value, glUniform1d);
}
void pge::OpenglShader::setOpenglDoubles(const std::string& name, double* values, int count) {
	set1v<double>(name, values, count, glUniform1dv);
}

void pge::OpenglShader::setOpenglVec2(const std::string& name, float x, float y) {
	set2<float>(name, x, y, glUniform2f);
}
void pge::OpenglShader::setOpenglVec2i(const std::string& name, int x, int y) {
	set2<int>(name, x, y, glUniform2i);
}

void pge::OpenglShader::setOpenglVec3(const std::string& name, float x, float y, float z) {
	set3<float>(name, x, y, z, glUniform3f);
}
void pge::OpenglShader::setOpenglVec3i(const std::string& name, int x, int y, int z) {
	set3<int>(name, x, y, z, glUniform3i);
}

void pge::OpenglShader::setOpenglVec4(const std::string& name, float x, float y, float z, float w) {
	set4<float>(name, x, y, z, w, glUniform4f);
}

void pge::OpenglShader::setOpenglVec4i(const std::string& name, int x, int y, int z, int w) {
	set4<int>(name, x, y, z, w, glUniform4i);
}


void pge::OpenglShader::setOpenglVec2s(const std::string& name, glm::vec2* values, int count) {
	set1v<float>(name, (float*) values, count, glUniform2fv);
}

void pge::OpenglShader::setOpenglVec2is(const std::string& name, glm::ivec2* values, int count) {
	set1v<int>(name, (int*)values, count, glUniform2iv);
}

void pge::OpenglShader::setOpenglVec3s(const std::string& name, glm::vec3* values, int count) {
	set1v<float>(name, (float*)values, count, glUniform3fv);
}
void pge::OpenglShader::setOpenglVec3is(const std::string& name, glm::ivec3* values, int count) {
	set1v<int>(name, (int*)values, count, glUniform3iv);
}
void pge::OpenglShader::setOpenglVec4s(const std::string& name, glm::vec4* values, int count) {
	set1v<float>(name, (float*)values, count, glUniform4fv);
}
void pge::OpenglShader::setOpenglVec4is(const std::string& name, glm::ivec4* values, int count) {
	set1v<int>(name, (int*)values, count, glUniform4iv);
}


void pge::OpenglShader::setOpenglVec2s(const std::string& name, std::vector<glm::vec2>& values){
	set1v<float>(name, (float*) &values, values.size(), glUniform2fv);
}
void pge::OpenglShader::setOpenglVec2is(const std::string& name, std::vector<glm::ivec2>& values){
	set1v<int>(name, (int*)&values, values.size(), glUniform2iv);
}
void pge::OpenglShader::setOpenglVec3s(const std::string& name, std::vector<glm::vec2>& values){
	set1v<float>(name, (float*)&values, values.size(), glUniform4fv);
}
void pge::OpenglShader::setOpenglVec3is(const std::string& name, std::vector<glm::ivec2>& values){
	set1v<int>(name, (int*)&values, values.size(), glUniform4iv);
}
void pge::OpenglShader::setOpenglVec4s(const std::string& name, std::vector<glm::vec2>& values){
	set1v<float>(name, (float*)&values, values.size(), glUniform4fv);
}
void pge::OpenglShader::setOpenglVec4is(const std::string& name, std::vector<glm::ivec2>& values){
	set1v<int>(name, (int*)&values, values.size(), glUniform4iv);
}

void pge::OpenglShader::setOpenglMat4(const std::string& name, glm::mat4& value) {
	auto ptr = glm::value_ptr(value);
	
	setMatrix(name, ptr, 1, glUniformMatrix4fv);
}
void pge::OpenglShader::setOpenglMat4s(const std::string& name, glm::mat4* values, int count) {
	float* a = (float*)malloc(count * 16 * sizeof(float));
	for (int i = 0; i < count; i++) {
		float* ptr = glm::value_ptr(values[i]);
		std::copy(ptr, ptr + 16, a + (16 * i));
	}
	setMatrix(name, a, count, glUniformMatrix4fv);
}

glm::vec4 pge::OpenglShader::getOpenglVec4(const std::string& name) const {
	return get4<float>(name, glGetUniformfv);
}

glm::mat4 pge::OpenglShader::getOpenglMat4(const std::string& name) const {
	glm::mat4 mat;
	getFN(name, (float*)&mat, 16);
	return mat;
}


template<typename N>
void pge::OpenglShader::set1(const std::string& name, N v, std::function<void(int, N)> func){
	int varLocation = getVar(name);
	func(varLocation, v);
}
template<typename N>
void pge::OpenglShader::set1v(const std::string& name, N* v, int count, std::function<void(int, int, N*)> func) {
	int varLocation = getVar(name);
	func(varLocation, count, v);
}

template<typename N>
void pge::OpenglShader::set2(const std::string& name, N x, N y, std::function<void(int, N, N)> func) {
	int varLocation = getVar(name);
	func(varLocation, x, y);
}

template<typename N>
void pge::OpenglShader::set3(const std::string& name, N x, N y, N z, std::function<void(int, N, N, N)> func) {
	int varLocation = getVar(name);
	func(varLocation, x, y, z);
}

template<typename N>
glm::vec<4, N, glm::defaultp> pge::OpenglShader::get4(const std::string& name, std::function<void(unsigned int, int, N*)> func) const {
	int varLocation = getVar(name);
	N* arr = (N*)malloc(4 * sizeof(N));
	func(program, varLocation, arr);
	return glm::vec<4, N, glm::defaultp>(*arr, arr[1], arr[2], arr[3]);
}

template<typename N>
void pge::OpenglShader::set4(const std::string& name, N x, N y, N z, N w, std::function<void(int, N, N, N, N)> func) {
	int varLocation = getVar(name);
	func(varLocation, x, y, z, w);
}

void pge::OpenglShader::setMatrix(const std::string& name, float* v, int count, std::function<void(int, int, GLboolean, float*)> func) {
	int varLocation = getVar(name);
	func(varLocation, count, false, v);
}

void pge::OpenglShader::getFN(const std::string& name, float* dst, int num) const {
	glGetUniformfv(program, getVar(name), dst);
}

pge::Uniforms pge::OpenglShader::compileOpenglUniforms(const std::vector<const ShaderModule*>& modules) const {
	std::vector<Uniform> list = {};
	for (auto module : modules) {
		for (auto& [name, type] : module->getUniforms()) {
			auto strnm = std::string(name);
			if (strnm.find('[') != std::string::npos && strnm.find(']') != std::string::npos) {
				auto newName = strnm.substr(0, strnm.find('['));
				// if(type == "bool") a[i] = pge::BoolsUniform(name);
				// else if (type == "int") a[i] = pge::IntsUniform(name);
				// else if (type == "uint") a[i] = pge::UIntsUniform(name);
				// else if (type == "float") a[i] = pge::FloatsUniform(name);
				// else if (type == "vec2") a[i] = pge::Vec2sUniform(name);
				// else if (type == "vec3") a[i] = pge::Vec3sUniform(name);
				// else if (type == "vec4") a[i] = pge::Vec4sUniform(name);
				// else if (type == "vec2i") a[i] = pge::Vec2isUniform(name);
				// else if (type == "vec3i") a[i] = pge::Vec3isUniform(name);
				// else if (type == "vec4i") a[i] = pge::Vec4isUniform(name);
				// else if (type == "mat4") a[i] = pge::Mat4sUniform(name);
			}
			else {
				// if (type == "bool") a[i] = pge::BoolUniform(name);
				// else if (type == "int") a[i] = pge::IntUniform(name);
				// else if (type == "uint") a[i] = pge::UIntUniform(name);
				// else if (type == "float") a[i] = pge::FloatUniform(name);
				// else if (type == "vec2") a[i] = pge::Vec2Uniform(name);
				// else if (type == "vec3") a[i] = pge::Vec3Uniform(name);
				if (type == "vec4") list.push_back(pge::Vec4Uniform(name));
				// else if (type == "vec2i") a[i] = pge::Vec2iUniform(name);
				// else if (type == "vec3i") a[i] = pge::Vec3iUniform(name);
				// else if (type == "vec4i") a[i] = pge::Vec4iUniform(name);
				else if (type == "mat4") list.push_back(pge::Mat4Uniform(name));
			}
		}
	}

	return Uniforms(list);
}

void pge::OpenglShader::del() {
	glDeleteProgram(program);
}