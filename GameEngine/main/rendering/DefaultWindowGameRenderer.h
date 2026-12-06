#pragma once

#include "WindowRenderer.h"
#include "Framebuffer.h"
#include "../window/WindowedGameEngine.h"
//#include "../objects/ObjectCollection.h"

namespace pge {

	class DefaultWindowGameRenderer : public WindowRenderer {
	private:
		Window* window;
		PresentingManager* manager;
		CameraI* camera;
		Framebuffer* framebuffer = manager->createFramebuffer(window->getFramebufferSize());

		glm::ivec2 viewportSize;
		float aspectRatio = 1.0f;
	public:

		glm::mat4 view;
		glm::mat4 projection;
		glm::mat4 guiProjection;

		DefaultWindowGameRenderer(Window* window, CameraI* camera, const std::function<PresentingManager*(Renderer*)>& managerFact) : window(window), camera(camera), viewportSize(window->getFramebufferSize()), manager(managerFact(this)) {}

		DefaultWindowGameRenderer(WindowedGameEngine<DefaultWindowGameRenderer>* engine, const std::string& name, const std::function<CameraI* (Window*)>& camera) : DefaultWindowGameRenderer(engine->getWindow(), camera(engine->getWindow()), [name, engine](Renderer* renderer) { return engine->getGraphicsApi()->createPresentingManager(name, engine->getWindow()); }) {}

		Window* getWindow() const override { return window; }
		CameraI* getCamera() override { return camera; }
		PresentingManager* getRenderingManager() const override { return manager; }

		const glm::mat4& getView() const override { return view; }
		const glm::mat4& getProjection() const override { return projection; }
		const glm::mat4& getGuiProjection() const override { return guiProjection; }
		const glm::ivec2& getViewportSize() const override { return viewportSize; }
		const glm::vec3& getViewPos() override { return getCamera()->cameraPos; }
		float getAspectRatio() const override { return aspectRatio; }

		virtual void init() override {
			camera->init();
			framebuffer->init();
		}

		void render(void* game, double tickDelta) override {
			view = getCamera()->getView();
			projection = getCamera()->getProjection();

			auto manager = getRenderingManager();
			if (!manager->beginPresentation()) return;

			manager->bindFramebuffer(framebuffer, getViewport(), glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), -1.0f);

			renderLayer<DefaultWindowGameRenderer>(0, game, tickDelta);

			//bool saved = framebuffer->getColour()->savePNG("debug");

			manager->endFramebuffer(framebuffer);
			manager->copyFramebuffer(framebuffer, window, this);
		}

		void updateAspectRatio(Window* window) override {
			viewportSize = window->getFramebufferSize();
			aspectRatio = window->getAspectRatio();
			getCamera()->updateAspectRatio(aspectRatio);
			framebuffer->setSize(viewportSize.x, viewportSize.y);
			getRenderingManager()->updateGui(guiProjection, aspectRatio);
			//manager.
		}

		virtual void del() {
			framebuffer->del();
			manager->del();
			camera->del();
			delete framebuffer, camera, manager;
		}
	};
}