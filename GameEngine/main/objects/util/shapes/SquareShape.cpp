#pragma once

#include "SquareShape.h"

pge::SquareShape::SquareShape(glm::vec2 bl, glm::vec2 tr, glm::vec2 tbl, glm::vec2 ttr) : IndicesShape(createVertices(bl, tr, tbl, ttr), 4, parts, 2, indices, 6), shape(Rect2D(bl, tr - bl)) {

}

pge::SquareShape::SquareShape() : SquareShape(glm::vec2(0.0f), glm::vec2(1.0f)) {

}

pge::Shape& pge::SquareShape::getShape() const {
    return (Shape&) shape;
}

glm::vec2 pge::SquareShape::getBL() const {
    float* vert = getVertices(NULL);
    return glm::vec2(*vert, vert[1]);
}
glm::vec2 pge::SquareShape::getTR() const {
    float* vert = getVertices(NULL);
    return glm::vec2(vert[8], vert[9]);
}

float* pge::SquareShape::createVertices(const glm::vec2& bl, const glm::vec2& tr, const glm::vec2& to, const glm::vec2& tf) {
    float verts[] = {
        bl.x, bl.y, to.x, to.y,
        bl.x, tr.y, to.x, tf.y,
        tr.x, tr.y, tf.x, tf.y,
        tr.x, bl.y, tf.x, to.y
    };
    float* arr = (float*)malloc(16 * sizeof(float));
    std::memcpy(arr, verts, 16 * sizeof(float));
    return arr;
}

unsigned int pge::SquareShape::parts[] = {2, 2};
unsigned int pge::SquareShape::indices[] = { 0, 1, 2, 2, 3, 0 };

std::map<std::string, pge::SquareShape> pge::SquareShape::squares = {};
pge::SquareShape& pge::SquareShape::getCenterSquareShape() {
    if(!squares.count("centerSquare")) squares["centerSquare"] = SquareShape(glm::vec2(-.5f, -.5f), glm::vec2(0.5f, 0.5f));
    return squares["centerSquare"];
}
pge::SquareShape& pge::SquareShape::getCornerSquareShape() {
    if (!squares.count("cornerSquare")) squares["cornerSquare"] = SquareShape(glm::vec2(0.0f, 0.0f), glm::vec2(1.0f, 1.0f));
    return squares["cornerSquare"];
}
pge::SquareShape& pge::SquareShape::getScreenSquareShape() {
    if (!squares.count("screenSquare")) squares["screenSquare"] = SquareShape(glm::vec2(-1.0f, -1.0f), glm::vec2(1.0f, 1.0f));
    return squares["screenSquare"];
}