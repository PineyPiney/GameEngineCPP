#pragma once

#include "Uniform.h"

namespace pge {

    class Vec3isUniform : public Uniform {
    public:
        Vec3isUniform(const char* name, std::function<glm::ivec3* (int*)> getter = [](int* i) { return (glm::ivec3*)NULL; });

        std::function<glm::ivec3* (int*)> getter;

        void apply(Shader& shader) override;
    };
}