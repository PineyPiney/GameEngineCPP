#pragma once

#include "Uniform.h"

namespace pge {

    class Vec2isUniform : public  Uniform {
    public:
        Vec2isUniform(const char* name, std::function<glm::ivec2*(int*)> getter = [](int* i) { return (glm::ivec2*) NULL; });

        std::function<glm::ivec2*(int*)> getter;

        void apply(Shader& shader) override;
    };
}