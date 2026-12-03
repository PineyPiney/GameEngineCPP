#pragma once

#include <glm/glm.hpp>

#include "RenderingManager.h"
#include "Viewport.h"

#include "../objects/Initialisable.h"

namespace pge {

    class Renderer : public Initialisable{
    public:

        virtual const glm::mat4& getView() const = 0;
        const glm::mat4* getViewPtr() { return &getView(); }
        virtual const glm::mat4& getProjection() const = 0;
        const glm::mat4* getProjectionPtr() { return &getProjection(); }
        virtual const glm::mat4& getGuiProjection() const = 0;
        const glm::mat4* getGuiProjectionPtr() { return &getGuiProjection(); }
        virtual const glm::ivec2& getViewportSize() const = 0;
        virtual const glm::vec3& getViewPos() = 0;
        virtual float getAspectRatio() const = 0;

        virtual RenderingManager* getRenderingManager() const = 0;

        const Viewport getViewport() const { return Viewport(glm::ivec2(0), getViewportSize()); }
    };
}