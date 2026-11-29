#pragma once

#include "Camera.h"

namespace pge {

    class OrthographicCamera : public Camera {
    public:
        OrthographicCamera(Window* window, glm::vec3 pos = glm::vec3(0, 0, 5), glm::vec3 up = glm::vec3(0, 1, 0), float height = 10);

        float getHeight() const { return height; }
        void setHeight(float height);

        glm::vec2 screenToWorld(glm::vec2 pos) const;
        glm::vec2 worldToScreen(glm::vec2 pos) const;

        virtual glm::mat4 getProjection() const override;
        virtual glm::vec2 getSpan() const override;
        virtual Ray getRay(glm::vec2* point) const override;

    private:
        float height;
    };
}