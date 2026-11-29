#pragma once

#include "Uniform.h"

namespace pge {

    class Vec2iUniform : public Uniform {
    public:
        Vec2iUniform(const char* name, std::function<glm::ivec2()> getter = []() { return glm::ivec2(0); });

        std::function<glm::ivec2()> getter;

        void apply(Shader& shader) override;
    };
}