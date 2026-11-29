#pragma once

#include <GLFW/glfw3.h>

#include "ControlType.h"
#include "InputState.h"

pge::InputState::InputState(short key, pge::ControlType controlType, uint8_t mods) : key(key), controlType(controlType), mods(mods) {}
pge::InputState::InputState(int key, pge::ControlType controlType, uint8_t mods) : key(key), controlType(controlType), mods(mods) {}
pge::InputState::InputState(char key, uint8_t mods, pge::ControlType controlType) : key(key), controlType(controlType), mods(mods) {}

char pge::InputState::c() const { return char(key); }
int pge::InputState::i() const { return (int)key; }

bool pge::InputState::shift() const { return (this->mods & GLFW_MOD_SHIFT) > 0; }
bool pge::InputState::control() const { return (this->mods & GLFW_MOD_CONTROL) > 0; }
bool pge::InputState::alt() const { return (this->mods & GLFW_MOD_ALT) > 0; }
bool pge::InputState::super() const { return (this->mods & GLFW_MOD_SUPER) > 0; }
bool pge::InputState::caps() const { return (this->mods & GLFW_MOD_CAPS_LOCK) > 0; }
bool pge::InputState::num() const { return (this->mods & GLFW_MOD_NUM_LOCK) > 0; }

bool pge::InputState::operator==(pge::InputState other) {
    return other.key == this->key &&
        other.controlType == this->controlType &&
        other.mods == this->mods;
}

std::ostream& pge::InputState::operator<<(std::ostream& str) {

    if (control()) str << "Ctrl + ";
    if (shift()) str << "Shift + ";
    if (alt()) str << "Alt + ";
    if (super()) str << "Super + ";
    if (caps()) str << "Caps + ";
    if (num()) str << "Num + ";

    std::string keyName;
    switch (controlType) {
    case pge::ControlType::KEYBOARD:
        keyName = pge::InputState::keyNames.count(key) ? pge::InputState::keyNames[key] : "Unknown";
        break;
    case pge::ControlType::MOUSE:
        keyName = pge::InputState::mouseKeyNames.count(key) ? pge::InputState::mouseKeyNames[key] : "Unknown";
        break;
    case pge::ControlType::GAMEPAD_BUTTON:
        keyName = pge::InputState::gamepadKeyNames.count(key) ? pge::InputState::gamepadKeyNames[key] : "Unknown";
        break;
    case pge::ControlType::GAMEPAD_AXIS:
        keyName = pge::InputState::gamepadAxisKeyNames.count(key) ? pge::InputState::gamepadAxisKeyNames[key] : "Unknown";
        break;
    }

    str << keyName;
    return str;
}

std::map<short, std::string> pge::InputState::keyNames{
            { GLFW_KEY_SPACE         , "SPACE" },
            { GLFW_KEY_APOSTROPHE    , "APOSTROPHE" },
            { GLFW_KEY_COMMA         , "COMMA" },
            { GLFW_KEY_MINUS         , "MINUS" },
            { GLFW_KEY_PERIOD        , "PERIOD" },
            { GLFW_KEY_SLASH         , "SLASH" },
            { GLFW_KEY_0             , "0" },
            { GLFW_KEY_1             , "1" },
            { GLFW_KEY_2             , "2" },
            { GLFW_KEY_3             , "3" },
            { GLFW_KEY_4             , "4" },
            { GLFW_KEY_5             , "5" },
            { GLFW_KEY_6             , "6" },
            { GLFW_KEY_7             , "7" },
            { GLFW_KEY_8             , "8" },
            { GLFW_KEY_9             , "9" },
            { GLFW_KEY_SEMICOLON     , "SEMICOLON" },
            { GLFW_KEY_EQUAL         , "EQUAL" },
            { GLFW_KEY_A             , "A" },
            { GLFW_KEY_B             , "B" },
            { GLFW_KEY_C             , "C" },
            { GLFW_KEY_D             , "D" },
            { GLFW_KEY_E             , "E" },
            { GLFW_KEY_F             , "F" },
            { GLFW_KEY_G             , "G" },
            { GLFW_KEY_H             , "H" },
            { GLFW_KEY_I             , "I" },
            { GLFW_KEY_J             , "J" },
            { GLFW_KEY_K             , "K" },
            { GLFW_KEY_L             , "L" },
            { GLFW_KEY_M             , "M" },
            { GLFW_KEY_N             , "N" },
            { GLFW_KEY_O             , "O" },
            { GLFW_KEY_P             , "P" },
            { GLFW_KEY_Q             , "Q" },
            { GLFW_KEY_R             , "R" },
            { GLFW_KEY_S             , "S" },
            { GLFW_KEY_T             , "T" },
            { GLFW_KEY_U             , "U" },
            { GLFW_KEY_V             , "V" },
            { GLFW_KEY_W             , "W" },
            { GLFW_KEY_X             , "X" },
            { GLFW_KEY_Y             , "Y" },
            { GLFW_KEY_Z             , "Z" },
            { GLFW_KEY_LEFT_BRACKET  , "LEFT BRACKET" },
            { GLFW_KEY_BACKSLASH     , "BACKSLASH" },
            { GLFW_KEY_RIGHT_BRACKET , "RIGHT BRACKET" },
            { GLFW_KEY_GRAVE_ACCENT  , "GRAVE ACCENT" },
            { GLFW_KEY_WORLD_1       , "WORLD 1" },
            { GLFW_KEY_WORLD_2       , "WORLD 2" },

            { GLFW_KEY_ESCAPE        , "ESCAPE" },
            { GLFW_KEY_ENTER         , "ENTER" },
            { GLFW_KEY_TAB           , "TAB" },
            { GLFW_KEY_BACKSPACE     , "BACKSPACE" },
            { GLFW_KEY_INSERT        , "INSERT" },
            { GLFW_KEY_DELETE        , "DELETE" },
            { GLFW_KEY_RIGHT         , "RIGHT" },
            { GLFW_KEY_LEFT          , "LEFT" },
            { GLFW_KEY_DOWN          , "DOWN" },
            { GLFW_KEY_UP            , "UP" },
            { GLFW_KEY_PAGE_UP       , "PAGE UP" },
            { GLFW_KEY_PAGE_DOWN     , "PAGE DOWN" },
            { GLFW_KEY_HOME          , "HOME" },
            { GLFW_KEY_END           , "END" },
            { GLFW_KEY_CAPS_LOCK     , "CAPS LOCK" },
            { GLFW_KEY_SCROLL_LOCK   , "SCROLL LOCK" },
            { GLFW_KEY_NUM_LOCK      , "NUM LOCK" },
            { GLFW_KEY_PRINT_SCREEN  , "PRINT SCREEN" },
            { GLFW_KEY_PAUSE         , "PAUSE" },
            { GLFW_KEY_F1            , "F1" },
            { GLFW_KEY_F2            , "F2" },
            { GLFW_KEY_F3            , "F3" },
            { GLFW_KEY_F4            , "F4" },
            { GLFW_KEY_F5            , "F5" },
            { GLFW_KEY_F6            , "F6" },
            { GLFW_KEY_F7            , "F7" },
            { GLFW_KEY_F8            , "F8" },
            { GLFW_KEY_F9            , "F9" },
            { GLFW_KEY_F10           , "F10" },
            { GLFW_KEY_F11           , "F11" },
            { GLFW_KEY_F12           , "F12" },
            { GLFW_KEY_F13           , "F13" },
            { GLFW_KEY_F14           , "F14" },
            { GLFW_KEY_F15           , "F15" },
            { GLFW_KEY_F16           , "F16" },
            { GLFW_KEY_F17           , "F17" },
            { GLFW_KEY_F18           , "F18" },
            { GLFW_KEY_F19           , "F19" },
            { GLFW_KEY_F20           , "F20" },
            { GLFW_KEY_F21           , "F21" },
            { GLFW_KEY_F22           , "F22" },
            { GLFW_KEY_F23           , "F23" },
            { GLFW_KEY_F24           , "F24" },
            { GLFW_KEY_F25           , "F25" },
            { GLFW_KEY_KP_0          , "KP_0" },
            { GLFW_KEY_KP_1          , "KP_1" },
            { GLFW_KEY_KP_2          , "KP_2" },
            { GLFW_KEY_KP_3          , "KP_3" },
            { GLFW_KEY_KP_4          , "KP_4" },
            { GLFW_KEY_KP_5          , "KP_5" },
            { GLFW_KEY_KP_6          , "KP_6" },
            { GLFW_KEY_KP_7          , "KP_7" },
            { GLFW_KEY_KP_8          , "KP_8" },
            { GLFW_KEY_KP_9          , "KP_9" },
            { GLFW_KEY_KP_DECIMAL    , "KP_DECIMAL" },
            { GLFW_KEY_KP_DIVIDE     , "KP_DIVIDE" },
            { GLFW_KEY_KP_MULTIPLY   , "KP_MULTIPLY" },
            { GLFW_KEY_KP_SUBTRACT   , "KP_SUBTRACT" },
            { GLFW_KEY_KP_ADD        , "KP_ADD" },
            { GLFW_KEY_KP_ENTER      , "KP_ENTER" },
            { GLFW_KEY_KP_EQUAL      , "KP_EQUAL" },
            { GLFW_KEY_LEFT_SHIFT    , "LEFT SHIFT" },
            { GLFW_KEY_LEFT_CONTROL  , "LEFT CONTROL" },
            { GLFW_KEY_LEFT_ALT      , "LEFT ALT" },
            { GLFW_KEY_LEFT_SUPER    , "LEFT SUPER" },
            { GLFW_KEY_RIGHT_SHIFT   , "RIGHT SHIFT" },
            { GLFW_KEY_RIGHT_CONTROL , "RIGHT CONTROL" },
            { GLFW_KEY_RIGHT_ALT     , "RIGHT ALT" },
            { GLFW_KEY_RIGHT_SUPER   , "RIGHT SUPER" },
            { GLFW_KEY_MENU          , "MENU" }
};

// Mouse Control Names
std::map<short, std::string> pge::InputState::mouseKeyNames{
    { GLFW_MOUSE_BUTTON_1, "Mouse 1" },
    { GLFW_MOUSE_BUTTON_2, "Mouse 2" },
    { GLFW_MOUSE_BUTTON_3, "Mouse 3" },
    { GLFW_MOUSE_BUTTON_4, "Mouse 4" },
    { GLFW_MOUSE_BUTTON_5, "Mouse 5" },
    { GLFW_MOUSE_BUTTON_6, "Mouse 6" },
    { GLFW_MOUSE_BUTTON_7, "Mouse 7" },
    { GLFW_MOUSE_BUTTON_8, "Mouse 8" }
};

// Joystick Control Names
std::map<short, std::string> pge::InputState::joystickKeyNames{
    { GLFW_JOYSTICK_1  , "Joystick 1" },
    { GLFW_JOYSTICK_2  , "Joystick 2" },
    { GLFW_JOYSTICK_3  , "Joystick 3" },
    { GLFW_JOYSTICK_4  , "Joystick 4" },
    { GLFW_JOYSTICK_5  , "Joystick 5" },
    { GLFW_JOYSTICK_6  , "Joystick 6" },
    { GLFW_JOYSTICK_7  , "Joystick 7" },
    { GLFW_JOYSTICK_8  , "Joystick 8" },
    { GLFW_JOYSTICK_9  , "Joystick 9" },
    { GLFW_JOYSTICK_10 , "Joystick 10" },
    { GLFW_JOYSTICK_11 , "Joystick 11" },
    { GLFW_JOYSTICK_12 , "Joystick 12" },
    { GLFW_JOYSTICK_13 , "Joystick 13" },
    { GLFW_JOYSTICK_14 , "Joystick 14" },
    { GLFW_JOYSTICK_15 , "Joystick 15" },
    { GLFW_JOYSTICK_16 , "Joystick 16" }
};

// Game Pad Control Names
std::map<short, std::string> pge::InputState::gamepadKeyNames{
    { GLFW_GAMEPAD_BUTTON_A            , "GAMEPAD_BUTTON_A" },
    { GLFW_GAMEPAD_BUTTON_B            , "GAMEPAD_BUTTON_B" },
    { GLFW_GAMEPAD_BUTTON_X            , "GAMEPAD_BUTTON_X" },
    { GLFW_GAMEPAD_BUTTON_Y            , "GAMEPAD_BUTTON_Y" },
    { GLFW_GAMEPAD_BUTTON_LEFT_BUMPER  , "GAMEPAD_BUTTON_LEFT_BUMPER" },
    { GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER , "GAMEPAD_BUTTON_RIGHT_BUMPER" },
    { GLFW_GAMEPAD_BUTTON_BACK         , "GAMEPAD_BUTTON_BACK" },
    { GLFW_GAMEPAD_BUTTON_START        , "GAMEPAD_BUTTON_START" },
    { GLFW_GAMEPAD_BUTTON_GUIDE        , "GAMEPAD_BUTTON_GUIDE" },
    { GLFW_GAMEPAD_BUTTON_LEFT_THUMB   , "GAMEPAD_BUTTON_LEFT_THUMB" },
    { GLFW_GAMEPAD_BUTTON_RIGHT_THUMB  , "GAMEPAD_BUTTON_RIGHT_THUMB" },
    { GLFW_GAMEPAD_BUTTON_DPAD_UP      , "GAMEPAD_BUTTON_DPAD_UP" },
    { GLFW_GAMEPAD_BUTTON_DPAD_RIGHT   , "GAMEPAD_BUTTON_DPAD_RIGHT" },
    { GLFW_GAMEPAD_BUTTON_DPAD_DOWN    , "GAMEPAD_BUTTON_DPAD_DOWN" },
    { GLFW_GAMEPAD_BUTTON_DPAD_LEFT    , "GAMEPAD_BUTTON_DPAD_LEFT" },
    { GLFW_GAMEPAD_BUTTON_CROSS        , "GLFW_GAMEPAD_BUTTON_CROSS" },
    { GLFW_GAMEPAD_BUTTON_CIRCLE       , "GLFW_GAMEPAD_BUTTON_CIRCLE" },
    { GLFW_GAMEPAD_BUTTON_SQUARE       , "GLFW_GAMEPAD_BUTTON_SQUARE" },
    { GLFW_GAMEPAD_BUTTON_TRIANGLE     , "GLFW_GAMEPAD_BUTTON_TRIANGLE"}
};

// Gamepad Axis Control Names
std::map<short, std::string> pge::InputState::gamepadAxisKeyNames{
    { GLFW_GAMEPAD_AXIS_LEFT_X        ,  "GAMEPAD_AXIS_LEFT_X" },
    { GLFW_GAMEPAD_AXIS_LEFT_Y        ,  "GAMEPAD_AXIS_LEFT_Y" },
    { GLFW_GAMEPAD_AXIS_RIGHT_X       ,  "GAMEPAD_AXIS_RIGHT_X" },
    { GLFW_GAMEPAD_AXIS_RIGHT_Y       ,  "GAMEPAD_AXIS_RIGHT_Y" },
    { GLFW_GAMEPAD_AXIS_LEFT_TRIGGER  ,  "GAMEPAD_AXIS_LEFT_TRIGGER" },
    { GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER ,  "GAMEPAD_AXIS_RIGHT_TRIGGER" }
};

