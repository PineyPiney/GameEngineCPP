#pragma once

#include "GameRenderer.h"
#include "PresentingManager.h"
#include "cameras/CameraI.h"
#include "../window/Window.h"

namespace pge {
	class WindowRenderer : public GameRenderer {
	public: 
		virtual Window* getWindow() const = 0;
		virtual CameraI* getCamera() = 0;

		virtual void updateAspectRatio(Window* window) = 0;

		virtual PresentingManager* getRenderingManager() const override = 0;
	};
}