#pragma once

#include "Uniform.h"

namespace pge {

    class UIntsUniform : public Uniform {
    public:
        UIntsUniform(const char* name, std::function<unsigned int* (int*)> getter = [](int* i) { return (unsigned int*)NULL; });

        std::function<unsigned int* (int*)> getter;

        void apply(Shader& shader) override;
    };
}