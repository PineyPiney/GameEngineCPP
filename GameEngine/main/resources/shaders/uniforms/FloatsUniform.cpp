#pragma once 

#include "FloatsUniform.h"
#include "../Shader.h"

pge::FloatsUniform::FloatsUniform(const char* name, std::function<float*(int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::FloatsUniform::apply(pge::Shader& shader) {
    int i;
    float* f = getter(&i);
    shader.setFloats(name, f, i);
}