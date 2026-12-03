#pragma once

#include "GraphicsApi.h"

#include "resources/OpenglResourceFactory.h"
#include "rendering/opengl/OpenglRenderingManager.h"
#include "rendering/opengl/OpenglPresentingManager.h"

namespace pge {
	class OpenglGraphics : public GraphicsApi {
	public:
		
		void init() override {}

		int getEnum(const GraphicsEnum& value) const override {
			return value.getOpengl();
		}
		bool invertY() const override {
			return false;
		}
		float minDepth() const override {
			return -1.0f;
		}
		ResourceFactory* createResourceFactory() const override {
			return new OpenglResourceFactory();
		}
		RenderingManager* createRenderingManager(const std::string& name) const override {
			return new OpenglRenderingManager();
		}
		PresentingManager* createPresentingManager(const std::string& name, Window* window) const override {
			return new OpenglPresentingManager(window);
		}
		void del() override {}
	};
}
