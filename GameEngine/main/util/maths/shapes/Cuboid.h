#pragma once

#include "Shape.h"

namespace pge {

    class Cuboid : Shape {
    public:

        Cuboid(glm::vec3 center, glm::vec3 rotation, glm::vec3 size);

        glm::vec3 center;
        glm::vec3 rotation;
        glm::vec3 size;
        glm::vec3 min;
        glm::vec3 max;

        virtual std::vector<glm::vec3> intersectedBy(Ray& ray) const override;
        virtual bool containsPoint(glm::vec3& point) const override;
    };
}