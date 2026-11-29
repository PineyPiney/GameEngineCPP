#pragma once

#include <glm/glm.hpp>

#include "IndicesShape.h"
#include "../../../util/maths/shapes/Rect2D.h"

namespace pge {
    class SquareShape : public IndicesShape {
    public:
        SquareShape(glm::vec2 bl, glm::vec2 tr, glm::vec2 tbl = glm::vec2(), glm::vec2 ttr = glm::vec2(1));
        SquareShape();
        Rect2D shape;

        Shape& getShape() const override;

        glm::vec2 getBL() const;
        glm::vec2 getTR() const;

        static float* createVertices(const glm::vec2& bl, const glm::vec2& tr, const glm::vec2& to, const glm::vec2& tf);

        static unsigned int parts[];
        static unsigned int indices[];

        static std::map<std::string, SquareShape> squares;
        static SquareShape& getCenterSquareShape();
        static SquareShape& getCornerSquareShape();
        static SquareShape& getScreenSquareShape();
    };
}