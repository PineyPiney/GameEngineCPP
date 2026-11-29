#pragma once

#include "Uniform.h"

namespace pge {

    class BoolsUniform : public Uniform {
    public:
        BoolsUniform(const char* name, std::function<bool* (int*)> getter = [](int* i) { return (bool*)NULL; });

        std::function<bool* (int*)> getter;

        virtual void apply(Shader& shader) override;
    };
}