#pragma once 

#include "Vec3Uniform.h"
#include "../Shader.h"

pge::Vec3Uniform::Vec3Uniform(const char* name, std::function<glm::vec3()> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec3Uniform::apply(pge::Shader& shader) {
    glm::vec3 v = getter();
    shader.setVec3(name, v);
}