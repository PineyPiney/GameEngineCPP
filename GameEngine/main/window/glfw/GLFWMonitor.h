#pragma once

#include <vector>

#include "../Monitor.h"
#include "GLFWVideoMode.h"

namespace pge {

    class GLFWMonitor : public Monitor {

    public:

        GLFWMonitor(GLFWmonitor* handle = glfwGetPrimaryMonitor());

        GLFWmonitor* getHandle() const;
        virtual glm::ivec2 getPos() const override;
        virtual glm::vec2 getContentScale() const override;
        virtual const char* getName() const override;
        virtual std::list<VideoMode*> getVideoModes() const override;
        virtual GLFWVideoMode* getVideoMode() const override;

        glm::ivec2 getPhysicalSize() const;
        const GLFWgammaramp* getGammaRamp() const;
        void setGammaRamp(GLFWgammaramp* gammaRamp);

        //glm::ivec2 getVec2i(std::function<void(long, int*, int*)> func);
        //glm::vec2 getVec2(std::function<void(long, float*, float*)> func);

        const static GLFWMonitor null;
        static GLFWMonitor primary;
        static GLFWMonitor* getAllMonitors();

        static void setMonitorCallback(GLFWmonitorfun callback);

    private:
        GLFWmonitor* handle;
    };
}