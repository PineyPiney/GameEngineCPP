#pragma once

#include "Uniform.h"

namespace pge {

    class Mat4sUniform : public Uniform {
    public:
        Mat4sUniform(const char* name, std::function<glm::mat4*(int*)> getter = [](int* i) { return (glm::mat4*)NULL; });

        std::function<glm::mat4*(int*)> getter;

        void apply(Shader& shader) override;
    };
}