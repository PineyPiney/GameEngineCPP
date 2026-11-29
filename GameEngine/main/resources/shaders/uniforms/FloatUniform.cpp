#pragma once 

#include "FloatUniform.h"
#include "../Shader.h"

pge::FloatUniform::FloatUniform(const char* name, std::function<float()> getter) : getter(getter) {
    this->name = name;
}

void pge::FloatUniform::apply(pge::Shader& shader) {
    float f = getter();
    shader.setFloat(name, f);
}