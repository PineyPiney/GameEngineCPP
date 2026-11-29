#pragma once 

#include "BoolsUniform.h"
#include "../Shader.h"

pge::BoolsUniform::BoolsUniform(const char* name, std::function<bool* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::BoolsUniform::apply(pge::Shader & shader) {
    int size;
    bool* b = getter(&size);
    shader.setBools(name, b, size);
}