#pragma once

#include "CameraI.h"

namespace pge {

    class Camera : public CameraI {
    public:

        Camera(Window* window, glm::vec3 pos = glm::vec3(0, 0, 5), glm::vec3 up = glm::vec3(0, 1, 0));

        virtual void init() override;

        virtual void setPos(glm::vec3& pos);

        virtual void translate(glm::vec3& vec);

        virtual void translate(glm::vec2& vec);

        virtual void updateCameraVectors();

        virtual void updateAspectRatio() override;

        virtual glm::mat4 getView() const override;

        virtual void del() override;
    };
}