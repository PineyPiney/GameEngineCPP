#pragma once

#include "Plane.h"

pge::Plane::Plane(glm::vec3 point, glm::vec3 normal) : point(point), normal(normal) {}

std::vector<glm::vec3> pge::Plane::intersectedBy(Ray& ray) const {
    // https://stackoverflow.com/a/8862483
    float dot = glm::dot(normal, ray.direction);

    // If the direction is perpendicular to the normal then they do not cross over
    if (abs(dot) < 1e-6) return {};

    // a is the distance along the ray to the intersection with the plane of the rectangle
    float a = glm::dot(point - ray.rayOrigin, normal) / dot;
    // return the point on the plane
    return { ray.rayOrigin + (ray.direction * a) };
}

bool pge::Plane::containsPoint(glm::vec3& point) const {

    auto [m, c] = getEquation();
    return abs(glm::dot(m, point) + c) < 1e-6;
}

std::pair<glm::vec3, float> pge::Plane::getEquation() const {
    glm::vec3 inv = -normal;
    float d = -glm::dot(inv, point);
    return { inv, d };
}