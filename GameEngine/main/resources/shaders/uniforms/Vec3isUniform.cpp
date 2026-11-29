#pragma once 

#include "Vec3isUniform.h"
#include "../Shader.h"

pge::Vec3isUniform::Vec3isUniform(const char* name, std::function<glm::ivec3*(int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec3isUniform::apply(pge::Shader& shader) {
    int i;
    glm::ivec3* v = getter(&i);
    shader.setVec3is(name, v, i);
}