#pragma once 

#include "Vec4isUniform.h"
#include "../Shader.h"

pge::Vec4isUniform::Vec4isUniform(const char* name, std::function<glm::ivec4* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec4isUniform::apply(pge::Shader& shader) {
    int i;
    glm::ivec4* v = getter(&i);
    shader.setVec4is(name, v, i);
}