#pragma once 

#include "Vec2isUniform.h"
#include "../Shader.h"

pge::Vec2isUniform::Vec2isUniform(const char* name, std::function<glm::ivec2* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::Vec2isUniform::apply(pge::Shader& shader) {
    int i;
    glm::ivec2* v = getter(&i);
    shader.setVec2is(name, v, i);
}