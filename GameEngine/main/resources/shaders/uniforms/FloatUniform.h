#pragma once

#include "Uniform.h"

namespace pge {

    class FloatUniform : public Uniform {
    public:
        FloatUniform(const char* name, std::function<float()> getter = []() { return 0; });

        std::function<float()> getter;

        void apply(Shader& shader) override ;
    };
}