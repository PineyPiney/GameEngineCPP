#pragma once

#include <map>
#include <iostream>

#include "ControlType.h"

namespace pge {

    class InputState {
    public:
        InputState(short key, ControlType controlType = ControlType::KEYBOARD, uint8_t mods = 0);
        InputState(int key, ControlType controlType = ControlType::KEYBOARD, uint8_t mods = 0);
        InputState(char key, uint8_t mods, ControlType controlType = ControlType::KEYBOARD);

        short key;
        ControlType controlType;
        uint8_t mods;

        char c() const;
        int i() const;

        bool shift() const;
        bool control() const;
        bool alt() const;
        bool super() const;
        bool caps() const;
        bool num() const;

        bool operator==(InputState other);

        std::ostream& operator<<(std::ostream& str);

        static std::map<short, std::string> keyNames;

        // Mouse Control Names
        static std::map<short, std::string> mouseKeyNames;

        // Joystick Control Names
        static std::map<short, std::string> joystickKeyNames;

        // Game Pad Control Names
        static std::map<short, std::string> gamepadKeyNames;

        // Gamepad Axis Control Names
        static std::map<short, std::string> gamepadAxisKeyNames;
    };
}