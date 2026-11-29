#pragma once

#include "Uniform.h"

namespace pge {

    class Vec4isUniform : public Uniform {
    public:
        Vec4isUniform(const char* name, std::function<glm::ivec4* (int*)> getter = [](int* i) { return (glm::ivec4*)NULL; });

        std::function<glm::ivec4* (int*)> getter;

        void apply(Shader& shader) override;
    };
}