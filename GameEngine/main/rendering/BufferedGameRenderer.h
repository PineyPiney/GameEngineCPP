#pragma once

#include "WindowRendererI.h"
#include "FrameBuffer.h"
//#include "../objects/ObjectCollection.h"

namespace pge {

    class BufferedGameRenderer : public WindowRendererI {
    public:

        FrameBuffer buffer = FrameBuffer();

        const glm::ivec2* getViewportSize() const override;
        const glm::vec3* getViewPos() const override;
        float getAspectRatio() const override;

        BufferedGameRenderer(pge::Window* window);

        virtual void init() override;

        virtual void clearFrameBuffer(FrameBuffer& buffer);

        //virtual void updateAspectRatio(const WindowI* window, ObjectCollection& objects) override;

        virtual void deleteFrameBuffers();

        virtual void del();

    protected:
        glm::ivec2 viewportSize = glm::ivec2(1);
        float aspectRatio = 1.0f;
    };
}