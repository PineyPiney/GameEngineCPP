#pragma once

#include "Line.h"

pge::Line::Line(glm::vec3 start, glm::vec3 end) : start(start), end(end) {
    grad = glm::normalize(start - end);
}

std::optional<glm::vec3> pge::Line::intersects(Plane& plane) {
    float dot = glm::dot(plane.normal, grad);

    // If the direction is perpendicular to the normal then they do not cross over
    if (abs(dot) < 1e-6) return {};

    // a is the distance along the ray to the intersection with the plane of the rectangle
    float a = glm::dot(plane.point - start, plane.normal) / dot;

    // return the point on the plane
    return start + grad * a;
}
