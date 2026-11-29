#pragma once

#include <string>
#include <functional>
#include <iostream>

#include <glm/glm.hpp>

#include "../../../rendering/RendererI.h"

namespace pge {

    class Shader;

    template<typename E>
    using UniformGetter = std::function<E>;

    class Uniform {

    public:
        Uniform(std::string name, std::function<void* (RendererI*)> getter, std::function<void(Shader*, std::string, const void*)> applier): name(name), getter(getter), applier(applier){}

        std::string name;
        std::function<const void*(RendererI*)> getter;
        std::function<void(Shader*, std::string, const void*)> applier;

        void apply(Shader* shader, RendererI* renderer) {
            applier(shader, name, getter(renderer));
        }

        std::ostream& operator<<(std::ostream& str) {
            str << "Uniform[" << name << "]";
            return str;
        }
    };
}
