#pragma once

#include <string>

#include "../util/GLFunc.h"
#include "../objects/Initialisable.h"

namespace pge {

    class Framebuffer : public Initialisable {
    public:

        Framebuffer();

        void init() override {}

        template <typename N>
        Framebuffer(glm::vec<2, N, glm::defaultp> size);

        unsigned int FBO = *generatePointers(1, glGenFramebuffers);
        unsigned int TCB = *generatePointers(1, glGenTextures);
        unsigned int RBO = *generatePointers(1, glGenRenderbuffers);

        int getWidth() const;
        void setWidth(int w);
        int getHeight() const;
        void setHeight(int h);
        int getInternalFormat() const;
        void setInternalFormat(int f);
        int getChannels() const;

        virtual void setSize(int width, int height);
        void setSize(const glm::ivec2& size);

        virtual void generate(int width = -1, int height = -1, int internalFormat = -1);
        virtual void generate(const glm::ivec2& size, int internalFormat = -1);

        virtual void bind() const;

        int savePNG(std::string file) const;

        void* getData(void* pixels = NULL) const;

        virtual void del();

        int parameter(int param) const;

        /**
            * Unbind Framebuffers, so that things are now drawn onto the screen
        */
        static void unbind();

        static int formatToChannels(int format);
    };
}