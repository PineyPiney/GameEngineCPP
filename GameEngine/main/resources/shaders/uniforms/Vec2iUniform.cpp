#pragma once 

#include "Vec2iUniform.h"
#include "../Shader.h"

pge::Vec2iUniform::Vec2iUniform(const char* name, std::function<glm::ivec2()> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec2iUniform::apply(pge::Shader& shader) {
    glm::ivec2 v = getter();
    shader.setVec2(name, v);
}