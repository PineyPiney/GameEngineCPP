#pragma once

#include "Uniform.h"
#include "../Shader.h"
#include "../../textures/Texture2D.h"

namespace pge {

    class TextureUniform : public Uniform {
    public:

        static void applier(Shader* shader, std::string name, const void* value) {
            shader->setTexture(name, (Texture*)value);
        }

        TextureUniform(std::string name, std::function<const Texture* (Renderer*)> getter = [](Renderer*) { return Texture2D::missing; }) : Uniform(name, [getter](Renderer* r) { return (void*)getter(r); }, applier) {}
    };
}