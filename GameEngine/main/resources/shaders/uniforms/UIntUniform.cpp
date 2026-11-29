#pragma once 

#include "UIntUniform.h"
#include "../Shader.h"

pge::UIntUniform::UIntUniform(const char* name, std::function<unsigned int()> getter) : getter(getter) {
    this->name = name;
}

void pge::UIntUniform::apply(pge::Shader& shader) {
    unsigned int i = getter();
    shader.setUInt(name, i);
}