#pragma once

#include "Uniform.h"

namespace pge {

    class IntsUniform : public Uniform {
    public:
        IntsUniform(const char* name, std::function<int*(int*)> getter = [](int* i) { return (int*)NULL; });

        std::function<int*(int*)> getter;

        void apply(Shader& shader) override;
    };
}