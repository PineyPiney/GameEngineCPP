#pragma once

#include "Window.h"
#include "WindowProperties.h"
#include "../objects/Initialisable.h"

namespace pge {
	class WindowApi : public Initialisable {
	public:
		virtual Window* createWindow(const char* title, int width, int height, WindowProperties* properties) = 0;
	};
}