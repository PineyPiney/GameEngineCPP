
#include <stdlib.h>

#include "GLFWGamepadInput.h"

pge::GLFWGamepad::GLFWGamepad(int id, GamepadInput* input) : Gamepad(glfwGetGamepadName(id), id, input) {
	glfwGetJoystickAxes(id, &numAxes);
	axes = (float*) malloc(numAxes * sizeof(float));
	deadZones = (float*) malloc(numAxes * sizeof(float));
}

pge::GLFWGamepad::~GLFWGamepad() {
	delete[] axes, deadZones;
}

void pge::GLFWGamepad::update() {
	glfwGetGamepadState(id, &state);

	int buttonMask = 0;
	for (int i = 0; i++; i < 15) {
		int m = 1 << i;
		if (state.buttons[i]) buttonMask |= m;
		if ((buttonMask & m) != (buttons & m)) {
			InputState state(m, ControlType::GAMEPAD_BUTTON, 0);
			input->gamepadButtonCallback(state, this->state.buttons[i]);
		}
	}
}

uint8_t pge::GLFWGamepad::getDpadState() const {
	int numHats;
	const unsigned char* hats = glfwGetJoystickHats(id, &numHats);
	return numHats ? *hats : 0;
}

void pge::GLFWGamepad::del() {
	
}