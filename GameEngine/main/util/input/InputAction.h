#pragma once

#include <optional>

#include "ControlType.h"

namespace pge {
	class InputAction {
	public:
		InputAction(ControlType type, short key, int action, std::optional<uint8_t> mods = {});

		ControlType type;
		short key;
		int action;
		std::optional<uint8_t> mods;
	};
}