#pragma once

#include "Uniform.h"

namespace pge {

    class Vec3Uniform : public Uniform {
    public:
        Vec3Uniform(const char* name, std::function<glm::vec3()> getter = []() { return glm::vec3(0); });

        std::function<glm::vec3()> getter;

        void apply(Shader& shader) override;
    };
}