#pragma once

#include "Uniform.h"

namespace pge {

    class IntUniform : public Uniform {
    public:
        IntUniform(const char* name, std::function<int(RendererI*)> getter = [](RendererI* r) { return 0; });

        std::function<int(RendererI*)> getter;

        void apply(Shader& shader, RendererI* renderer) override;
    };
}