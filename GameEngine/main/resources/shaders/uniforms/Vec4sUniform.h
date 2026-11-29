#pragma once

#include "Uniform.h"

namespace pge {

    class Vec4sUniform : public Uniform {
    public:
        Vec4sUniform(const char* name, std::function<glm::vec4*(int*)> getter = [](int* i) { return (glm::vec4*) NULL; });

        std::function<glm::vec4*(int*)> getter;

        void apply(Shader& shader) override;
    };
}