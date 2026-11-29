#pragma once

#include <string>
#include <list>

#include <glm/glm.hpp>

#include "VideoMode.h"

namespace pge {

    class Monitor {
    public:
        /**
         * - [physicalSize]: The physical size of the Monitor in millimeters
         * - [videoModes]: All Video Modes supported by the monitor
         * - [videoMode]: The current Video Mode being used by the monitor
         */

        virtual glm::ivec2 getPos() const = 0;
        virtual glm::vec2 getContentScale() const = 0;
        virtual const char* getName() const = 0;
        virtual std::list<VideoMode*> getVideoModes() const = 0;
        virtual VideoMode* getVideoMode() const = 0;
    };
}