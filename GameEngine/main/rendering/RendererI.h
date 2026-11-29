#pragma once

#include <glm/glm.hpp>

#include "../objects/Initialisable.h"

namespace pge {

    class RendererI : public Initialisable{
    public:

        virtual const glm::mat4* getView() const = 0;
        virtual const glm::mat4* getProjection() const = 0;
        virtual const glm::mat4* getGuiProjection() const = 0;
        virtual const glm::ivec2* getViewportSize() const = 0;
        virtual const glm::vec3* getViewPos() const = 0;
        virtual float getAspectRatio() const = 0;

        virtual void render(void* game, double tickDelta) = 0;
        virtual void clear();
    };
}