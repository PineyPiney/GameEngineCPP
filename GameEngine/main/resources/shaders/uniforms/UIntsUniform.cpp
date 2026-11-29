#pragma once 

#include "UIntsUniform.h"
#include "../Shader.h"

pge::UIntsUniform::UIntsUniform(const char* name, std::function<unsigned int* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::UIntsUniform::apply(pge::Shader& shader) {
    int i;
    unsigned int* u = getter(&i);
    shader.setUInts(name, u, i);
}