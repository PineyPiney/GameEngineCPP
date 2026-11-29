#pragma once

#include <iostream>

#include <glm/glm.hpp>

//#include "../extension_functions/VecExtensions.h"

namespace pge {

    class Ray {
    public:
        Ray(glm::vec3 rayOrigin, glm::vec3 direction);
        glm::vec3 rayOrigin, direction;

        friend std::ostream& operator<<(std::ostream& str, const Ray& ray) {
            //str << "Ray[" << ray.rayOrigin << ", " << ray.direction << "]";
            return str;
        }
    };
}