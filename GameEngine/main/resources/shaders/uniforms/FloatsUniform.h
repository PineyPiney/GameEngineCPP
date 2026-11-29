#pragma once

#include "Uniform.h"

namespace pge {

    class FloatsUniform : public Uniform {
    public:
        FloatsUniform(const char* name, std::function<float* (int*)> getter = [](int* i) { return (float*)NULL; });

        std::function<float* (int*)> getter;

        void apply(Shader& shader) override;
    };
}