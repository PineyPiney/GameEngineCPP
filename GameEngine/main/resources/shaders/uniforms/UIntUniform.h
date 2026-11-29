#pragma once

#include "Uniform.h"

namespace pge {

    class UIntUniform : public Uniform {
    public:
        UIntUniform(const char* name, std::function<unsigned int()> getter = []() { return 0; });

        std::function<unsigned int()> getter;

        void apply(Shader& shader) override;
    };
}