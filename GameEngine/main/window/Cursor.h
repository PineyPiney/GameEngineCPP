#pragma once

#include <GLFW/glfw3.h>

#include "../objects/Deletable.h"

//#include "../GameEngineI.h"

namespace pge {

    class Cursor : public Deletable {

    public:
        void* handle;
        Cursor(void* handle) : handle(handle) {}
    };
}