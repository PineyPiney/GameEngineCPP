#pragma once

#include <vector>
#include <functional>

#include "Gamepad.h"
#include "../Input.h"
#include "../InputState.h"

namespace pge {

    class Inputs;

    class GamepadInput : public Input {
    public:

        std::vector<Gamepad*> connectedGamepads = {};

        std::function<void(InputState& state, int action)> gamepadButtonCallback = [](auto, auto) {};
        std::function<void(Gamepad* gamepad)> gamepadConnectCallback = [](auto){};
        std::function<void(Gamepad* gamepad)> gamepadDisconnectCallback = [](auto){};


        // Because GLFW doesn't have a callback for gamepad inputs they must be surveyed every render loop
        void update() override;

        virtual Gamepad* getController(int id);

        void setDefaultController(std::function<int()> current, std::function<void(Gamepad*)> set);

        void del() override;

    };
}
