#pragma once

#include "../../objects/Initialisable.h"
#include "../../util/raycasting/Ray.h"
#include "../../window/Window.h"

namespace pge {
	
    class CameraI : public Initialisable {
    public:

        Window* window;

        virtual glm::vec3& getCameraPos() const { return (glm::vec3&) cameraPos; }
        glm::vec3 cameraUp;

        glm::vec3 cameraFront;
        glm::vec3 cameraRight;

        glm::vec3 cameraMinPos;
        glm::vec3 cameraMaxPos;

        glm::vec2 range;

        virtual void updateAspectRatio() = 0;
        virtual glm::mat4 getView() const = 0;
        virtual glm::mat4 getProjection() const = 0;
        virtual glm::vec2 getSpan() const = 0;
        virtual Ray getRay(glm::vec2* point = NULL) const = 0;

    protected:
        glm::vec3 cameraPos;
    };
}