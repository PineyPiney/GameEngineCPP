#pragma once

#include <map>
#include <algorithm>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "Rect2D.h"
#include "../glm_maths.h"

pge::Rect2D::Rect2D(glm::vec2 origin, float length1, float length2, float angle) : origin(origin), length1(length1), length2(length2), angle(angle) {}
pge::Rect2D::Rect2D(glm::vec2 origin, glm::vec2 size, float angle) : Rect2D(origin, size.x, size.y, angle){}

glm::vec2 pge::Rect2D::getSize() const {
    return glm::vec2(length1, length2);
}
glm::vec2 pge::Rect2D::getSide1() const {
    return glm::vec2(length1 * cos(angle), length1 * -sin(angle));
}
glm::vec2 pge::Rect2D::getSide2() const {
    return glm::vec2(length1 * sin(angle), length1 * cos(angle));
}

glm::vec2 pge::Rect2D::getNormal1() const {
    return glm::normalize(normal(getSide1()));
}
glm::vec2 pge::Rect2D::getNormal2() const{
    return glm::normalize(normal(getSide2()));
}

std::vector<glm::vec2> pge::Rect2D::getPoints() const {
    return { origin, origin + getSide1(), origin + getSide2(), origin + getSide1() + getSide2() };
}

float pge::Rect2D::overlap1D(const glm::vec2& normal, const Rect2D& other) const {
    glm::vec2 range1 = projectTo(normal);
    glm::vec2 range2 = other.projectTo(normal);

    if (range2.x > range1.y || range2.y < range1.x) return 0.0f;
    else {
        float val1 = range2.x - range1.y;
        float val2 = range2.y - range1.x;
        return -val1 < val2 ? val1 : val2;
    }
}

glm::vec2 pge::Rect2D::overlapVector(const Rect2D& other) const {


    glm::vec2 normal;
    float length = INFINITY;

    for (auto& n : normals(&other)) {
        float len = overlap1D(n, other);

        // If there is a normal direction that they don't overlap in then there is no overlap at all
        if (len == 0.0f) return glm::vec2();

        if (abs(len) < abs(length)) {
            normal = n;
            length = len;
        }
    }
    return normal * length;
}

bool pge::Rect2D::intersects(const Rect2D& other) const {
    for (auto& n : normals(&other)) {
        if (!overlap1D(n, other)) return false;
    }
    return true;
}

glm::vec2 pge::Rect2D::projectTo(const glm::vec2& normal) const {

    glm::vec2 acc(INFINITY, -INFINITY);
    for (auto& p : getPoints()) {
        auto pp = projectOn(p, normal);
        auto p = glm::length(pp) * ((angleOf(pp) >= M_PI) ? -1 : 1);
        acc.x = fminf(acc.x, p);
        acc.y = fmaxf(acc.y, p);
    }
    return acc;
}

std::vector<glm::vec2> pge::Rect2D::normals(const Rect2D* other) const {
    if (other == NULL || fmodf(angle, (float)M_PI * 0.5f) == fmodf(other->angle, (float)M_PI * 0.5f)) return { getNormal1(), getNormal2() };
    else return { getNormal1(), getNormal2(), other->getNormal1(), other->getNormal2() };
}

pge::Shape& pge::Rect2D::transformedBy(const glm::mat4& model) const {
    glm::vec2 scale = glm::vec2(getScale(model));
    float rotation = glm::eulerAngles(getRotation(model)).z;
    Rect2D rec = Rect2D((glm::rotate(origin, rotation) * scale) + glm::vec2(getTranslation(model)), getSize() * scale, angle - rotation);
    return rec;
}

std::vector<glm::vec3> pge::Rect2D::intersectedBy(const Ray& ray) const {

    // https://stackoverflow.com/a/8862483
    float dot = glm::dot(glm::vec3(0, 0, 1), ray.direction);

    // If the direction is perpendicular to the normal then they do not cross over
    if (abs(dot) < 1e-6) return {};

    // a is the distance along the ray to the intersection with the plane of the rectangle
    float a = glm::dot(glm::vec3(origin, 0) - ray.rayOrigin, glm::vec3(0, 0, 1)) / dot;
    // return the point on the plane
    return { ray.rayOrigin + (ray.direction * a) };
}
bool pge::Rect2D::containsPoint(const glm::vec3& point) const {
    // https://stackoverflow.com/a/8862483

    // P0P is the vector from the origin on the plane to the intersection
    glm::vec3 P0P = point - glm::vec3(origin, 0);

    // That vector is then projected onto the sides of the rect, if those projections are shorter than both sides
    // then the point is inside the rect
    auto q1 = projectOn(P0P, glm::vec3(getSide1(), 0));
    auto q2 = projectOn(P0P, glm::vec3(getSide2(), 0));

    // For both projections check that the projection is a shorter version of the rectangle side
    bool q1b = ((q1.x != (float)0 && getSide1().x / q1.x >= 1) || getSide1().x == (float)0) && ((q1.y != (float)0 && getSide1().y / q1.y >= 1) || getSide1().y == (float)0);
    bool q2b = ((q2.x != (float)0 && getSide2().y / q2.x >= 1) || getSide2().x == (float)0) && ((q2.y != (float)0 && getSide2().y / q2.y >= 1) || getSide2().y == (float)0);

    return q1b && q2b;
}

std::ostream& pge::Rect2D::operator<<(std::ostream& str) {
    str << "Rect2D[" << origin << "]";
    return str;
}
