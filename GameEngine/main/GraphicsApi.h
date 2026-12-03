#pragma once

#include <functional>

#include "objects/Initialisable.h"
#include "resources/ResourceFactory.h"
#include "rendering/PresentingManager.h"
#include "util/GraphicsEnum.h"
#include "window/Window.h"

namespace pge {

	class GraphicsApi : public Initialisable {
	public:

		virtual int getEnum(const GraphicsEnum& value) const = 0;
		virtual bool invertY() const = 0;
		virtual float minDepth() const = 0;

		virtual ResourceFactory* createResourceFactory() const = 0;
		virtual RenderingManager* createRenderingManager(const std::string& name) const = 0;
		virtual PresentingManager* createPresentingManager(const std::string& name, Window* window) const = 0;
	};
}