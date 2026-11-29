#pragma once

#include <numeric>
#include <glad/glad.h>

#include "VertexShape.h"

int size;

pge::VertexShape::VertexShape(int size): size(size) {
    glGenVertexArrays(1, &VAO);
}

void pge::VertexShape::bind() {
    glBindVertexArray(VAO);
}

void pge::VertexShape::bindAndDraw(int mode) {
    bind();
    draw(mode);
}

void pge::VertexShape::setAttribs(std::map<unsigned int, std::pair<int, unsigned int>> data) {

    int stride = std::accumulate(std::begin(data), std::end(data), 0, [](const int previous, const std::pair<int, std::pair<int, int>>& pair) {
        return previous + (dataSizes[pair.second.first] * pair.second.second);
    });

    long long step = 0;
    for (auto& [index, attrib] : data) {
        int type = attrib.first;
        int size = attrib.second;

        glEnableVertexAttribArray(index);

        switch(type) {
        case GL_FLOAT: glVertexAttribPointer(index, size, type, false, stride, (void*)step); break;
        case GL_INT: glVertexAttribIPointer(index, size, type, stride, (void*)step); break;
        }

        step += (static_cast<long long>(size) * dataSizes[type]);
    }
}

void pge::VertexShape::setAttribs(unsigned int size, unsigned int* parts, int type) {
    std::map<unsigned int, std::pair<int, unsigned int>> map = {};
    for (int i = 0; i < size; i++) {
        map[i] = { type, parts[i] };
    }
    setAttribs(map);
}

void pge::VertexShape::del() {
    glDeleteVertexArrays(1, &VAO);
}

void* pge::VertexShape::getBuffer(int buffer, int* size, int target) {
    if (!size) {
        int s;
        size = &s;
    }
    glGetBufferParameteriv(target, GL_BUFFER_SIZE, size);
    void* data = malloc(*size);
    glGetBufferSubData(target, 0, *size, data);
    return data;
}

std::map<int, int> pge::VertexShape::dataSizes = {
    { GL_FLOAT, (int) sizeof(float) },
    { GL_INT, (int) sizeof(int) }
};

