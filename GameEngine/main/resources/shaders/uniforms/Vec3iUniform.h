#pragma once

#include "Uniform.h"

namespace pge {

    class Vec3iUniform : public Uniform {
    public:
        Vec3iUniform(const char* name, std::function<glm::ivec3()> getter = []() { return glm::ivec3(0); });

        std::function<glm::ivec3()> getter;

        void apply(Shader& shader) override;
    };
}