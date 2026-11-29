#pragma once

#include "VertexShape.h"

namespace pge {

    class IndicesShape : public VertexShape {
    public:
        IndicesShape(float* vertices, unsigned int numVert, unsigned int* parts, unsigned int numParts, unsigned int* indices, unsigned int numInd);

        virtual void bind() override;

        virtual void draw(int mode) override;

        virtual void drawInstanced(int amount, int mode) override;

        float* getVertices(int* size) const override;

        void* getElements(int* size);

        virtual void del() override;

    private:

        unsigned int VBO = *generatePointers(1, glGenBuffers);
        unsigned int EBO = *generatePointers(1, glGenBuffers);
    };
}