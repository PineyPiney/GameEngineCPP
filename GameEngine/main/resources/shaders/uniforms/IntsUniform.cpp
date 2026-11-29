#pragma once 

#include "IntsUniform.h"
#include "../Shader.h"

pge::IntsUniform::IntsUniform(const char* name, std::function<int* (int*)> getter) : getter(getter) {
    this->name = name;
}

void pge::IntsUniform::apply(pge::Shader& shader) {
    int i;
    int* f = getter(&i);
    shader.setInts(name, f, i);
}