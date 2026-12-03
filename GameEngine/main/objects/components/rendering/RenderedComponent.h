#pragma once

#include "../Component.h"
#include "../../../rendering/Renderer.h"
#include "../../../rendering/meshes/Mesh.h"

namespace pge {
    class RenderedComponent : public Component {
    public:

        bool visible = true;

        RenderedComponent(GameObject& parent) : Component(parent) {}

        virtual std::vector<Mesh*> getMeshes() const = 0;

        virtual void render(Renderer* renderer, double tickDelta) = 0;

    };
}