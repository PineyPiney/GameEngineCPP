#pragma once

#include "../../../Timer.h"

#include "../../../window/Window.h"

pge::MouseInput::MouseInput(Window* window): window(window) {

}

const pge::CursorPosition& pge::MouseInput::getLastPos() {
    return lastPos;
}

const pge::CursorPosition& pge::MouseInput::getCursorOffset() {
    return cursorOffset;
}

const std::map<short, float>& pge::MouseInput::getButtonStates() {
    return buttonStates;
}

void pge::MouseInput::update() {
    for (auto const &[button, buttonTime] : buttonStates) {
        if (buttonTime != -1 && Timer::frameTime > buttonTime + 1) {
            InputState state(button, ControlType::MOUSE, 0);
            mouseButtonCallback(state, GLFW_REPEAT);
        }
    }
}

bool pge::MouseInput::getButton(short button) {
    return buttonStates[button] != -1;
}

void pge::MouseInput::setCursorAt(const CursorPosition& pos, bool drag) {
    window->setCursorPos((double) pos.pixels.x, (double) window->getHeight() - pos.pixels.y);
    if (!drag) lastPos = pos;
}

void pge::MouseInput::setCursorAt(const glm::vec2& pos, bool drag) {
    CursorPosition cursorPos(pos, window);
    setCursorAt(cursorPos, drag);
}

void pge::MouseInput::processMouseButtons(short button, int action, uint8_t mods) {
    buttonStates[button] = (action == 1) ? (float) pge::Timer::frameTime : -1;
    InputState input(button, ControlType::MOUSE, mods);
    mouseButtonCallback(input, action);
}

