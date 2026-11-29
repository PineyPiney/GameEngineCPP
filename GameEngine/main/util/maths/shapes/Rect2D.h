#pragma once

#include "Shape.h"

namespace pge {

    class Rect2D : public Shape {
    public:
        Rect2D(glm::vec2 origin, float length1, float length2, float angle = 0);
        Rect2D(glm::vec2 origin, glm::vec2 size, float angle = 0);

        glm::vec2 origin;
        float length1;
        float length2;
        float angle;

        glm::vec2 getSize() const;
        glm::vec2 getSide1() const;
        glm::vec2 getSide2() const;

        glm::vec2 getNormal1() const;
        glm::vec2 getNormal2() const;

        std::vector<glm::vec2> getPoints() const;

        float overlap1D(const glm::vec2& normal, const Rect2D& other) const;

        glm::vec2 overlapVector(const Rect2D& other) const;

        bool intersects(const Rect2D& other) const;

        glm::vec2 projectTo(const glm::vec2& normal) const;

        std::vector<glm::vec2> normals(const Rect2D* other) const;

        virtual Shape& transformedBy(const glm::mat4& model) const override;
        virtual std::vector<glm::vec3> intersectedBy(const Ray& ray) const override;
        virtual bool containsPoint(const glm::vec3& point) const override;

        std::ostream& operator<<(std::ostream& str);
    };
}