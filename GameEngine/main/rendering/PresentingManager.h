#pragma once

#include "RenderingManager.h"
#include "Framebuffer.h"
#include "../window/Window.h"

namespace pge {
	class PresentingManager : public RenderingManager {
	public:
		virtual bool beginPresentation() = 0;
		virtual void copyFramebuffer(Framebuffer* framebuffer, Window* window, Renderer* renderer) = 0;
		virtual void drawFramebuffer(Framebuffer* framebuffer, Mesh* mesh, Window* window, Renderer* renderer) = 0;
	};
}