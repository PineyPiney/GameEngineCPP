#pragma once 

#include "Vec3iUniform.h"
#include "../Shader.h"

pge::Vec3iUniform::Vec3iUniform(const char* name, std::function<glm::ivec3()> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec3iUniform::apply(pge::Shader& shader) {
    glm::ivec3 b = getter();
    shader.setVec3i(name, b);
}