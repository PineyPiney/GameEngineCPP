#pragma once

#include "InputAction.h"

pge::InputAction::InputAction(ControlType type, short key, int action, std::optional<uint8_t> mods) : type(type), key(key), action(action), mods(mods) {

}