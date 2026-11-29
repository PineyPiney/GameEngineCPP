#pragma once 

#include "Vec3sUniform.h"
#include "../Shader.h"

pge::Vec3sUniform::Vec3sUniform(const char* name, std::function<glm::vec3*(int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec3sUniform::apply(pge::Shader& shader) {
    int i;
    glm::vec3* b = getter(&i);
    shader.setVec3s(name, b, i);
}