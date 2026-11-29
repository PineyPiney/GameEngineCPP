//do you have a hernia
#pragma once

#include "../GameEngineI.h"
#include "Window.h"
//#include "../util/input/Inputs.h"

namespace pge {

    class WindowedGameEngineI {
    public:

        virtual Window* getWindow() const = 0;
        virtual void setInputCallbacks() = 0;
    };
}