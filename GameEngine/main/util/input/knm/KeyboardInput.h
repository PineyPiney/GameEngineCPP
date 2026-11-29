#pragma once

#include <functional>

#include "../Input.h"
#include "../InputState.h"

namespace pge {

    class Window;

    class KeyboardInput : public Input {
    public:

        KeyboardInput(Window* window);

        std::function<void(InputState& state, int action)> keyCallback = [](auto, auto) {};
        std::function<void(unsigned int codepoint)> charCallback = [](unsigned int) {};

    private:
        Window* window;
    };
}