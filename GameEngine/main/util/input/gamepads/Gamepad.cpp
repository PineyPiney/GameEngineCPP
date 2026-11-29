#pragma once

#include <cmath>

#include "GamepadInput.h"

pge::Gamepad::Gamepad(const char* name, int id, GamepadInput* input) : name(name), id(id), input(input) {}

void pge::Gamepad::updateButtons(int buttonMask) {
    for (int i = 0; i < 32; i++) {
        int m = 1 << i;
        if ((buttonMask & m) != (buttons & m)) {
            InputState state(m, ControlType::GAMEPAD_BUTTON, 0);
            input->gamepadButtonCallback(state, (buttonMask >> i) & 1);
        }
    }
    buttons = buttonMask;
}

void pge::Gamepad::updateButton(int button, bool state) {
    if (state) {
        if (!(buttons & button)) {
            InputState state(button, ControlType::GAMEPAD_BUTTON, 0);
            input->gamepadButtonCallback(state, 1);
            buttons |= button;
        }
    }
    else if (buttons & button) {
        InputState state(button, ControlType::GAMEPAD_BUTTON, 0);
        input->gamepadButtonCallback(state, 0);
        buttons &= ~button;
    }
}

void pge::Gamepad::updateAxis(int axis, float state){
    float newValue = abs(state) < deadZones[axis] ? 0.0f : state;
    float oldValue = axes[axis];
    if (oldValue == newValue) return;

    axes[axis] = newValue;

    if (newValue > 0) {
        if (oldValue <= 0) {
            InputState state(axis, ControlType::GAMEPAD_AXIS, 0);
            input->gamepadButtonCallback(state, 1);
        }
    }
    else if (newValue < 0) {
        if (oldValue >= 0) {
            InputState state(axis, ControlType::GAMEPAD_AXIS, 0);
            input->gamepadButtonCallback(state, 2);
        }
    }
    else if (oldValue != 0) {
        InputState state(axis, ControlType::GAMEPAD_AXIS, 0);
        input->gamepadButtonCallback(state, 0);
    }
}

bool pge::Gamepad::getButton(int button) {
    return buttons & button;
}
/*

void pge::Gamepad::update(){
    // This function edits state to contain the correct information
    glfwGetGamepadState(id, &state);

    for (int i = 0; i < 6; i++) {
        updateAxis(i, state.axes[i], input);
    }
    for (int i = 0; i < 15; i++) {
        updateButton(i, state.buttons[i], input);
    }
}
*/