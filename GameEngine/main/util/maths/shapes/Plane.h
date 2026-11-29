#pragma once

#include "Shape.h"

namespace pge {

    class Plane : public Shape {
    public:

        Plane(glm::vec3 point, glm::vec3 normal);

        glm::vec3 point;
        glm::vec3 normal;

        virtual std::vector<glm::vec3> intersectedBy(Ray& ray) const override;

        virtual bool containsPoint(glm::vec3& point) const override;

        virtual std::pair<glm::vec3, float> getEquation() const;
    };
}