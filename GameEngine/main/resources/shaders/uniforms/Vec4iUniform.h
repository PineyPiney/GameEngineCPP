#pragma once

#include "Uniform.h"

namespace pge {

    class Vec4iUniform : public Uniform {
    public:
        Vec4iUniform(const char* name, std::function<glm::ivec4()> getter = []() { return glm::ivec4(0); });

        std::function<glm::ivec4()> getter;

        void apply(Shader& shader) override;
    };
}