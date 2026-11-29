#pragma once 

#include "BoolUniform.h"
#include "../Shader.h"

pge::BoolUniform::BoolUniform(const char* name, std::function<bool ()> getter) : getter(getter) {
    this->name = name;
}

void pge::BoolUniform::apply(pge::Shader& shader) {
    bool b = getter();
    shader.setBool(name, b);
}