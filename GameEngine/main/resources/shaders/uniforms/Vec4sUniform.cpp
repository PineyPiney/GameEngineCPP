#pragma once 

#include "Vec4sUniform.h"
#include "../Shader.h"

pge::Vec4sUniform::Vec4sUniform(const char* name, std::function<glm::vec4* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec4sUniform::apply(pge::Shader& shader) {
    int i;
    glm::vec4* v = getter(&i);
    shader.setVec4s(name, v, i);
}