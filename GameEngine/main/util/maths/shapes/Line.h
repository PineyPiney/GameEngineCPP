#pragma once

#include <optional>

#include <glm/glm.hpp>

#include "Plane.h"

namespace pge {

    class Line {
    public:

        Line(glm::vec3 start, glm::vec3 end);

        glm::vec3 start;
        glm::vec3 end;
        glm::vec3 grad;

        // https://stackoverflow.com/a/8862483
        std::optional<glm::vec3> intersects(Plane& plane);
    };
}