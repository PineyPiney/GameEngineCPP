//do you have a hernia
#pragma once

#include "Window.h"
#include "../GameEngineI.h"
#include "../GraphicsApi.h"
//#include "../util/input/Inputs.h"

namespace pge {

    class WindowedGameEngineI {
    public:

        virtual Window* getWindow() const = 0;
        virtual GraphicsApi* getGraphicsApi() = 0;
        virtual void setInputCallbacks() = 0;
    };
}