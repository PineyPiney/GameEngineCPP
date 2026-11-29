#pragma once 

#include "IntUniform.h"
#include "../Shader.h"

pge::IntUniform::IntUniform(const char* name, std::function<int(RendererI*)> getter) : getter(getter) {
    this->name = name;
}

void pge::IntUniform::apply(pge::Shader& shader, RendererI* renderer) {
    int i = getter(renderer);
    shader.setInt(name, i);
}