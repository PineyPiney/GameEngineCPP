#pragma once

#include <algorithm>

#include "GamepadInput.h"

void pge::GamepadInput::update() {
    for (Gamepad* gamepad : connectedGamepads) {
        gamepad->update();
    }
}

pge::Gamepad* pge::GamepadInput::getController(int id) {
    auto pad = std::find_if(connectedGamepads.begin(), connectedGamepads.end(), [id](Gamepad* gamepad) {
        return gamepad->id == id;
    });
    return (pad == connectedGamepads.end()) ? NULL : *pad;
}

void pge::GamepadInput::setDefaultController(std::function<int()> current, std::function<void(Gamepad*)> set) {
    gamepadConnectCallback = [current, set](Gamepad* gamepad) {
        if (current() != -1) set(gamepad);
    };
    gamepadDisconnectCallback = [current, set](Gamepad* gamepad) {
        if (current() == gamepad->id) set(NULL);
    };

    Gamepad* gamepad = connectedGamepads.front();
    if (gamepad) set(gamepad);
}

void pge::GamepadInput::del() {
    for (Gamepad* gamepad : connectedGamepads) delete gamepad;
    connectedGamepads.clear();
}

/*
void pge::GamepadInput::removeGamepad(int jid) {
    for (int i = 0; i < connectedGamepads.size(); i++) {
        if (connectedGamepads[i].id == jid) connectedGamepads.erase(connectedGamepads.begin() + i);
        return;
    }
}

void pge::GamepadInput::addAction(pge::InputAction action) {
    actions.push_back(action);
}

void pge::GamepadInput::input() {
    for (auto gamepad : connectedGamepads) {
        gamepad.input(this);
    }
}

const GLFWjoystickfun pge::GamepadInput::defaultFun = [](int jid, int evnt) {
    switch (evnt) {
    case GLFW_CONNECTED: connectedGamepads.push_back(pge::GamePad(jid));
    case GLFW_DISCONNECTED: removeGamepad(jid);
    }
};


void pge::GamepadInput::setJoystickCallback(GLFWjoystickfun callback) {
    glfwSetJoystickCallback(callback);
}
*/