#pragma once

#include "Camera.h"

namespace pge {

    class PerspectiveCamera : Camera {
    public:

        PerspectiveCamera(Window * window, glm::vec3 pos = glm::vec3(0, 0, 5), glm::vec3 up = glm::vec3(0, 1, 0), double yaw = -90.0, double pitch = 0.0, float fov = 90);

        double cameraYaw;
        double cameraPitch;

        glm::vec3 screenToWorld(glm::vec2& screenPos) const;

        glm::vec2 worldToScreen(glm::vec3& worldPos) const;

        virtual glm::mat4 getProjection() const override;

        virtual glm::vec2 getSpan() const override;

        virtual Ray getRay(glm::vec2* point) const override;

        virtual void updateCameraVectors() override;

    private:
        float FOV;
        void setFOV(float fov);
    };
}