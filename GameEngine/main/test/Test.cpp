#pragma once

#include "Test.h"
#include "TestEngine.h"
#include "test2D/Game2D.h"

#include "../GameEngineI.h"
#include "../OpenglGraphics.h"

#include "../rendering/RenderingManager.h"
#include "../rendering/cameras/OrthographicCamera.h"

#include "../window/glfw/GLFWManager.h"
#include "../window/WindowProperties.h"

template<typename G>
void run(std::function<G*(pge::WindowedGameEngineI*)> screen, pge::WindowApi& windowApi = pge::GLFWManager::getInstance());

void test2D() {

	auto creator = [](pge::WindowedGameEngineI* engine) {
		auto e = new pge::Game2D(engine);
		return e;
	};

	run<pge::Game2D>(creator, pge::GLFWManager::getInstance());
}


void test3D() {
//    run(::Game3D);
}


template<typename G>
void run(std::function<G*(pge::WindowedGameEngineI*)> screen, pge::WindowApi& windowApi) {

	windowApi.init();
	pge::WindowProperties properties;
	properties.opengl(3, 3, 4)->vSync(true);
	auto window = windowApi.createWindow("OpenGL Window", 1600, 900, &properties);
	window->init();

	pge::OpenglGraphics graphics;
	graphics.init();
	//TextureLoader.setFlags("fonts/Large Font.png", 1);

	auto engine = pge::TestEngine<G>(window, &graphics, screen);
	engine.run();

	window->del();
	delete window;
}

