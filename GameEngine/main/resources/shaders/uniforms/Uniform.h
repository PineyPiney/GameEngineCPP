#pragma once

#include <string>
#include <functional>
#include <iostream>

#include <glm/glm.hpp>

#include "../../../rendering/Renderer.h"

namespace pge {

    class Shader;

    template<typename E>
    using UniformGetter = std::function<E>;

    class Uniform {

    public:
        Uniform(std::string name, std::function<void* (Renderer*)> getter, std::function<void(Shader*, std::string, const void*)> applier): name(name), getter(getter), applier(applier){}

        std::string name;
        std::function<const void*(Renderer*)> getter;
        std::function<void(Shader*, std::string, const void*)> applier;

        void apply(Shader* shader, Renderer* renderer) {
            applier(shader, name, getter(renderer));
        }

        std::ostream& operator<<(std::ostream& str) {
            str << "Uniform[" << name << "]";
            return str;
        }
    };
}
