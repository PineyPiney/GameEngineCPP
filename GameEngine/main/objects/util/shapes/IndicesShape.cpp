#pragma once

#include "IndicesShape.h"

pge::IndicesShape::IndicesShape(float* vertices, unsigned int numVerts, unsigned int* parts, unsigned int numParts, unsigned int* indices, unsigned int numInd): VertexShape(numInd) {

    glBindVertexArray(VAO);

    unsigned int vertSize = 0;
    for (int i = 0; i < numParts; i++) vertSize += parts[i];

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertSize * numVerts, vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * numInd, indices, GL_STATIC_DRAW);

    // How to read non-indices array
    setAttribs(numParts, parts);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void pge::IndicesShape::bind() {
    VertexShape::bind();
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
}

void pge::IndicesShape::draw(int mode) {
    glDrawElements(mode, size, GL_UNSIGNED_INT, 0);
}

void pge::IndicesShape::drawInstanced(int amount, int mode) {
    glDrawElementsInstanced(mode, size, GL_UNSIGNED_INT, 0, amount);
}

float* pge::IndicesShape::getVertices(int* size) const {
    return (float*) getBuffer(VBO, size);
}

void* pge::IndicesShape::getElements(int* size) {
    return getBuffer(EBO, size, GL_ELEMENT_ARRAY_BUFFER);
}

void pge::IndicesShape::del() {
    VertexShape::del();
    glDeleteBuffers(1, &VBO);
}
