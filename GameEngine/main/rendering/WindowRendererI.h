#pragma once

#include "RendererI.h"
#include "cameras/CameraI.h"
#include "../window/Window.h"
//#include "../objects/ObjectCollection.h"

namespace pge {

    class WindowRendererI : public RendererI {
    public:
        WindowRendererI(Window* window): window(window) {}

        Window* window;

        virtual CameraI& getCamera() const = 0;
        //virtual void updateAspectRatio(const WindowI* window, ObjectCollection& objects) = 0;
    };
}