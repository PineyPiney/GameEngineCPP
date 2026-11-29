#pragma once

#include <map>

#include "../../Deletable.h"
#include "../../../util/GLFunc.h"
#include "../../../util/maths/shapes/Shape.h"

namespace pge {

    class VertexShape : public Deletable {
    public:

        VertexShape(int size);

        unsigned int VAO;
        int size;

        virtual Shape& getShape() const = 0;

        virtual void bind();

        virtual void draw(int mode = GL_TRIANGLES) = 0;

        void bindAndDraw(int mode = GL_TRIANGLES);

        virtual void drawInstanced(int amount, int mode = GL_TRIANGLES) = 0;

        void setAttribs(std::map<unsigned int, std::pair<int, unsigned int>> data);
        void setAttribs(unsigned int size, unsigned int* parts, int type = GL_FLOAT);

        virtual float* getVertices(int* size) const = 0;

        void del();

        static void* getBuffer(int buffer, int* size, int target = GL_ARRAY_BUFFER);

        static std::map<int, int> dataSizes;
    };
}