#pragma once 

#include "Vec2sUniform.h"
#include "../Shader.h"

pge::Vec2sUniform::Vec2sUniform(const char* name, std::function<glm::vec2* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec2sUniform::apply(pge::Shader& shader) {
    int i;
    glm::vec2* v = getter(&i);
    shader.setVec2s(name, v, i);
}