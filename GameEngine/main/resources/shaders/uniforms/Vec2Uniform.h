#pragma once

#include "Uniform.h"

namespace pge {

    class Vec2Uniform : public Uniform {
    public:
        Vec2Uniform(const char* name, std::function<glm::vec2()> getter = []() { return glm::vec2(0); });

        std::function<glm::vec2()> getter;

        void apply(Shader& shader) override;
    };
}