#pragma once

#include "Uniforms.h"
#include "UniformInclude.h"

/*
void pge::Uniforms::setBoolUniform(const char* name, std::function<bool()> getter){
    set<pge::BoolUniform, bool>(name, getter);
}

void pge::Uniforms::setBoolsUniform(const char* name, std::function<bool* (int*)> getter) {
    setv<pge::BoolsUniform, bool>(name, getter);
}

void pge::Uniforms::setIntUniform(const char* name, std::function<int()> getter) {
    set<pge::IntUniform, int>(name, getter);
}

void pge::Uniforms::setIntsUniform(const char* name, std::function<int* (int*)> getter) {
    setv<pge::IntsUniform, int>(name, getter);
}

void pge::Uniforms::setUIntUniform(const char* name, std::function<unsigned int()> getter) {
    set<pge::UIntUniform, unsigned int>(name, getter);
}

void pge::Uniforms::setUIntsUniform(const char* name, std::function<unsigned int*(int*)> getter) {
    setv<pge::UIntsUniform, unsigned int>(name, getter);
}

void pge::Uniforms::setFloatUniform(const char* name, std::function<float()> getter) {
    set<pge::FloatUniform, float>(name, getter);
}

void pge::Uniforms::setFloatsUniform(const char* name, std::function<float*(int*)> getter) {
    setv<pge::FloatsUniform, float>(name, getter);
}

void pge::Uniforms::setVec2UniformR(const char* name, std::function<glm::vec2(RendererI)> getter) {
    set<pge::Vec2Uniform, glm::vec2>(name, getter);
}

void pge::Uniforms::setVec2iUniformR(const char* name, std::function<glm::ivec2(RendererI)> getter) {
    set<pge::Vec2iUniform, glm::ivec2>(name, getter);
}

void pge::Uniforms::setVec2sUniform(const char* name, std::function<glm::vec2* (int*)> getter) {
    setv<pge::Vec2sUniform, glm::vec2>(name, getter);
}

void pge::Uniforms::setVec2isUniform(const char* name, std::function<glm::ivec2* (int*)> getter) {
    setv<pge::Vec2isUniform, glm::ivec2>(name, getter);
}

void pge::Uniforms::setVec3UniformR(const char* name, std::function<glm::vec3(RendererI)> getter) {
    set<pge::Vec3Uniform, glm::vec3>(name, getter);
}

void pge::Uniforms::setVec3iUniform(const char* name, std::function<glm::ivec3()> getter) {
    set<pge::Vec3iUniform, glm::ivec3>(name, getter);
}

void pge::Uniforms::setVec3sUniform(const char* name, std::function<glm::vec3* (int*)> getter) {
    setv<pge::Vec3sUniform, glm::vec3>(name, getter);
}

void pge::Uniforms::setVec3isUniform(const char* name, std::function<glm::ivec3* (int*)> getter) {
    setv<pge::Vec3isUniform, glm::ivec3>(name, getter);
}

void pge::Uniforms::setVec4UniformR(const char* name, std::function<glm::vec4(RendererI)> getter) {
    set<pge::Vec4Uniform, glm::vec4>(name, getter);
}
*/

void pge::Uniforms::setVec4Uniform(const char* name, std::function<const glm::vec4*()> getter) {
    set(name, getter);
}

/*
void pge::Uniforms::setVeci4Uniform(const char* name, std::function<glm::ivec4()> getter) {
    set<pge::Vec4iUniform, glm::ivec4>(name, getter);
}

void pge::Uniforms::setVec4sUniform(const char* name, std::function<glm::vec4* (int*)> getter) {
    setv<pge::Vec4sUniform, glm::vec4>(name, getter);
}

void pge::Uniforms::setVec4isUniform(const char* name, std::function<glm::ivec4* (int*)> getter) {
    setv<pge::Vec4isUniform, glm::ivec4>(name, getter);
}
*/

void pge::Uniforms::setMat4UniformR(const char* name, std::function<const glm::mat4*(RendererI*)> getter) {
    set(name, getter);
}

void pge::Uniforms::setMat4Uniform(const char* name, std::function<const glm::mat4*()> getter) {
    set(name, getter);
}

//void pge::Uniforms::setMat4sUniform(const char* name, std::function<glm::mat4* (int*)> getter) {
//    setv<pge::Mat4sUniform, glm::mat4>(name, getter);
//}

//template<typename E>
void pge::Uniforms::set(const char* name, std::function<const void*()> getter) {
    Uniform* uniform = operator[](name);
    if(uniform) uniform->getter = [getter](RendererI*) { return getter(); };
}

void pge::Uniforms::set(const char* name, std::function<const void*(RendererI*)> getter) {
    Uniform* uniform = operator[](name);
    if (uniform) uniform->getter = getter;
}

template<typename U, typename E>
void pge::Uniforms::setv(const char* name, std::function<E* (int*)> getter) {

}