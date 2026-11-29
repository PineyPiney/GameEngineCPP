#pragma once

#include "Uniform.h"

namespace pge {

    class Vec2sUniform : public Uniform {
    public:
        Vec2sUniform(const char* name, std::function<glm::vec2* (int*)> getter = [](int* i) { return (glm::vec2*)NULL; });

        std::function<glm::vec2* (int*)> getter;

        void apply(Shader& shader) override;
    };
}