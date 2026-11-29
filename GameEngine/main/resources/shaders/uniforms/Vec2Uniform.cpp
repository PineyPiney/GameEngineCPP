#pragma once 

#include "Vec2Uniform.h"
#include "../Shader.h"

pge::Vec2Uniform::Vec2Uniform(const char* name, std::function<glm::vec2()> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec2Uniform::apply(pge::Shader& shader) {
    glm::vec2 v = getter();
    shader.setVec2(name, v);
}