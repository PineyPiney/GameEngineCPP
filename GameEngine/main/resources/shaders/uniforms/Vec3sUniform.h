#pragma once

#include "Uniform.h"

namespace pge {

    class Vec3sUniform : public Uniform {
    public:
        Vec3sUniform(const char* name, std::function<glm::vec3* (int*)> getter = [](int* i) { return (glm::vec3*)NULL; });

        std::function<glm::vec3* (int*)> getter;

        void apply(Shader& shader) override ;
    };
}