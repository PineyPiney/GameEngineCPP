#pragma once

#include <vector>

#include "../../raycasting/Ray.h"

namespace pge {

    class Shape {

        virtual Shape& transformedBy(const glm::mat4& model) const = 0;

        virtual std::vector<glm::vec3> intersectedBy(const Ray& ray) const = 0;
        virtual bool containsPoint(const glm::vec3& point) const = 0;
    };
}