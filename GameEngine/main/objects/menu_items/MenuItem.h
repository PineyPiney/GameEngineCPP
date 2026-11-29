#pragma once

#include "../GameObject.h"

namespace pge {

    class MenuItem : public GameObject {
    public:

        MenuItem(std::string name);

        virtual void init() override;

        void os(glm::vec2& origin, glm::vec2& size);
        void os(glm::vec3& origin, glm::vec2& size);
    };
}