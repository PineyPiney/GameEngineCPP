#pragma once

#include "Uniform.h"
#include "../Shader.h"

namespace pge {

    class Vec4Uniform : public Uniform {
    public:

        static void applier(Shader* shader, std::string name, const void* value) {
            shader->setVec4(name, *((glm::vec4*)value));
        }

        inline static glm::vec4 o = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

        Vec4Uniform(std::string name, std::function<const glm::vec4*(RendererI*)> getter = [](RendererI*) { return &Vec4Uniform::o; }) : Uniform(name, [getter](RendererI* r) { return (void*)getter(r); }, applier) {}
    };
}