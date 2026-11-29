#pragma once 

#include "Vec4iUniform.h"
#include "../Shader.h"

pge::Vec4iUniform::Vec4iUniform(const char* name, std::function<glm::ivec4()> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec4iUniform::apply(pge::Shader& shader) {
    glm::ivec4 v = getter();
    shader.setVec4i(name, v);
}