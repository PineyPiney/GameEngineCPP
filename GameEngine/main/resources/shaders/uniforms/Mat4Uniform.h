#pragma once

#include "Uniform.h"
#include "../Shader.h"

namespace pge {

    class Mat4Uniform : public Uniform {
    public:

        static void applier(Shader* shader, std::string name, const void* value) {
            shader->setMat4(name, *((glm::mat4*)value));
        }

        inline static glm::mat4 o = glm::mat4(1.0f);

        Mat4Uniform(std::string name, std::function<const glm::mat4*(RendererI*)> getter = [](RendererI*) { return &Mat4Uniform::o; }) : Uniform(name, [getter](RendererI* r) { return (void*) getter(r); }, applier) {}
    };
}