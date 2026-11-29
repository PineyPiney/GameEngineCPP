#pragma once

#include <GLFW/glfw3.h>

#include "../../../objects/Deletable.h"

namespace pge {

    class GamepadInput;

    class Gamepad : public Deletable {

    public:
        Gamepad(const char* name, int id, GamepadInput* input);

        const char* name;
        int id = 0;
        GamepadInput* input;
        int buttons = 0;

        // Joy stick and trigger values
        int numAxes;
        float* axes;
        float* deadZones;

        // This function is called every render cycle for every connected gamepad
        virtual void update() = 0;

		void updateButtons(int buttonMask);

        void updateButton(int button, bool state);
    
        void updateAxis(int axis, float state);

        bool getButton(int button);


		static const int BUTTON_A = 0x1;
		static const int BUTTON_B = 0x2;
		static const int BUTTON_X = 0x4;
		static const int BUTTON_Y = 0x8;
		static const int BUTTON_DPAD_UP = 0x10;
		static const int BUTTON_DPAD_RIGHT = 0x20;
		static const int BUTTON_DPAD_DOWN = 0x40;
		static const int BUTTON_DPAD_LEFT = 0x80;

		static const int BUTTON_LEFT_BUMPER = 0x100;
		static const int BUTTON_RIGHT_BUMPER = 0x200;
		static const int BUTTON_LEFT_THUMB = 0x400;
		static const int BUTTON_RIGHT_THUMB = 0x800;
		static const int BUTTON_OPTIONS = 0x1000;
		static const int BUTTON_GUIDE = 0x2000;
		static const int BUTTON_BACK = 0x4000;
		static const int BUTTON_CROSS = BUTTON_A;
		static const int BUTTON_CIRCLE = BUTTON_B;
		static const int BUTTON_SQUARE = BUTTON_X;
		static const int BUTTON_TRIANGLE = BUTTON_Y;

		static const int AXIS_LEFT_X = GLFW_GAMEPAD_AXIS_LEFT_X;
		static const int AXIS_LEFT_Y = GLFW_GAMEPAD_AXIS_LEFT_Y;
		static const int AXIS_RIGHT_X = GLFW_GAMEPAD_AXIS_RIGHT_X;
		static const int AXIS_RIGHT_Y = GLFW_GAMEPAD_AXIS_RIGHT_Y;
		static const int AXIS_LEFT_TRIGGER = GLFW_GAMEPAD_AXIS_LEFT_TRIGGER;
		static const int AXIS_RIGHT_TRIGGER = GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER;
    };
}