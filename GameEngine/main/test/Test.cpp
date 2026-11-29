#pragma once

#include "../GameEngineI.h"
#include "../util/SystemValues.h"

#include "../window/glfw/GLFWManager.h"
#include "../window/WindowProperties.h"

#include "Test.h"
#include "TestEngine.h"
#include "test2D/Game2D.h"
#include "../rendering/cameras/OrthographicCamera.h"

#include "../resources/FileResourcesLoader.h"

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

    auto fileResources = pge::FileResourcesLoader(directory + "resources");
    //TextureLoader.setFlags("fonts/Large Font.png", 1);

    auto engine = pge::TestEngine<G>(window, fileResources, screen);
    engine.run();

    window->del();
    delete window;
}

