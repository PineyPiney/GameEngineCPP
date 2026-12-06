#pragma once

#include <string>
#include "../objects/Initialisable.h"
#include "../resources/textures/Texture2D.h"

namespace pge {

    class Framebuffer : public Initialisable {
    public:
        virtual Texture2D* getColour() = 0;
        virtual Texture2D* getDepth() = 0;
        virtual int getWidth() = 0;
        virtual int getHeight() = 0;

        virtual void setSize(int width, int height) = 0;
        void setSize(const glm::ivec2& size) { setSize(size.x, size.y); }
    };
}