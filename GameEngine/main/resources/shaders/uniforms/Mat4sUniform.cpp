#pragma once 

#include "Mat4sUniform.h"
#include "../Shader.h"

pge::Mat4sUniform::Mat4sUniform(const char* name, std::function<glm::mat4* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Mat4sUniform::apply(pge::Shader& shader) {
    int i;
    glm::mat4* m = getter(&i);
    shader.setMat4s(name, m, i);
}