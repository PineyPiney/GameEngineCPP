#pragma once


#include "Cuboid.h"
#include "../maths.h"
#include "../../extension_functions/VecExtensions.h"

pge::Cuboid::Cuboid(glm::vec3 center, glm::vec3 rotation, glm::vec3 size) : center(center), rotation(rotation), size(size) {
    min = center - (size * 0.5f);
    max = min + size;
}

std::vector<glm::vec3> pge::Cuboid::intersectedBy(Ray& ray) const {
    glm::mat4 rotationMatrix = glm::inverse(rotate(getI(), rotation));
    glm::vec3 rotatedOrigin = transformedBy(ray.rayOrigin, rotationMatrix);
    glm::vec3 rotatedDir = transformedBy(ray.direction, rotationMatrix);

    glm::vec3 rotatedCenter = transformedBy(center, rotationMatrix);
    glm::vec3 rotatedMin = rotatedCenter - (size * 0.5f);
    glm::vec3 rotatedMax = rotatedMin + size;

    glm::vec3 invMag = (float)1 / rotatedDir;
    // The distances of the ray to the boundaries of the box,
    // scaled to the direction of the ray, so it can be considered
    // the number of steps the ray must take to reach the boundary
    glm::vec3 stepsToMin = (rotatedMin - rotatedOrigin) * invMag;
    glm::vec3 stepsToMax = (rotatedMax - rotatedOrigin) * invMag;

    glm::vec2 minmaxX = (stepsToMin.x < stepsToMax.x) ? glm::vec2(stepsToMin.x, stepsToMax.x) : glm::vec2(stepsToMax.x, stepsToMin.x);
    glm::vec2 minmaxY = (stepsToMin.y < stepsToMax.y) ? glm::vec2(stepsToMin.y, stepsToMax.y) : glm::vec2(stepsToMax.y, stepsToMin.y);
    glm::vec2 minmaxZ = (stepsToMin.z < stepsToMax.z) ? glm::vec2(stepsToMin.z, stepsToMax.z) : glm::vec2(stepsToMax.z, stepsToMin.z);

    float lastEnter = fmaxf(fmax(minmaxX.x, minmaxY.x), minmaxZ.x);
    float firstExit = fmaxf(fmax(minmaxX.y, minmaxY.y), minmaxZ.y);
    if (lastEnter < firstExit) return { ray.rayOrigin + (ray.direction * lastEnter), ray.rayOrigin + (ray.direction * firstExit) };
    else return {};
}
bool pge::Cuboid::containsPoint(glm::vec3& point) const {
    if (min.x > point.x || point.x > max.x) return false;
    if (min.y > point.y || point.y > max.y) return false;
    return (min.z < point.z&& point.z < max.z);
}
