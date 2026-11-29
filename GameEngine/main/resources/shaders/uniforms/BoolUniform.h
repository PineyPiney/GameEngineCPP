#pragma once

#include "Uniform.h"

namespace pge {

    class BoolUniform : public Uniform {
    public:
        BoolUniform(const char* name, std::function<bool()> getter = []() { return true; });

        std::function<bool ()> getter;

        virtual void apply(Shader& shader) override;
    };
}