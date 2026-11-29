#pragma once

#include "WindowedGameEngineI.h"
#include "WindowGameLogic.h"
#include "../GameEngine.h"  

namespace pge {

    template<typename R>
    class WindowedGameEngine : public GameEngine<R>, public WindowedGameEngineI {
    public:

        WindowedGameEngine(ResourcesLoader& resourcesLoader);

        virtual void init() override;
        virtual void gameLoop() override;
        virtual void setInputCallbacks() override;
        virtual void update(float interval) override;
        virtual void render(double tickDelta) override;
        virtual void input() override;
        virtual bool shouldRun() override;
        virtual void cleanUp() override;

        static void framebufferCallback(Window* window);
    };

    template<typename R>
    pge::WindowedGameEngine<R>::WindowedGameEngine(pge::ResourcesLoader& loader) : GameEngine<R>(loader) {

    }

    template<typename R>
    void pge::WindowedGameEngine<R>::init() {
        GameEngine<R>::init();

        this->getActiveScreen().open();
        getWindow()->setFrameBufferResizeCallback(framebufferCallback);

        setInputCallbacks();
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::gameLoop() {
        GameEngine<R>::gameLoop();

        if (!getWindow()->getVSync()) GameEngine<R>::sync();
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::setInputCallbacks() {
        getWindow()->getInputs().getInput<MouseInput>()->cursorMoveCallback = [this](auto m, auto d) { ((WindowGameLogic<R>&) this->getActiveScreen()).onCursorMove(m, d); };
        getWindow()->getInputs().getInput<MouseInput>()->mouseScrollCallback = [this](glm::vec2& s) { ((WindowGameLogic<R>&) this->getActiveScreen()).onScroll(s); };
        getWindow()->getInputs().getInput<KeyboardInput>()->keyCallback = [this](InputState& s, int a) {
            auto engine = this;
            auto screen = ((WindowGameLogic<R>*) & (this->getActiveScreen()));
            screen->onInput(s, a);
        };
        getWindow()->getInputs().getInput<KeyboardInput>()->charCallback = [this](unsigned int k) { ((WindowGameLogic<R>&) this->getActiveScreen()).onType(k); };
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::update(float interval) {
        GameEngine<R>::update(interval);
        this->getActiveScreen().update(interval, getWindow()->getInputs());
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::render(double tickDelta) {
        ((pge::GameLogic<R>&) (this->getActiveScreen())).render(tickDelta);
        getWindow()->update();
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::input() {
        getWindow()->getInputs().input();
    }

    template<typename R>
    bool pge::WindowedGameEngine<R>::shouldRun() {
        return !getWindow()->getShouldClose();
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::cleanUp() {
        GameEngine<R>::cleanUp();
        glfwTerminate();
    }

    template<typename R>
    void pge::WindowedGameEngine<R>::framebufferCallback(Window* window) {
        ((WindowGameLogic<R>&) ((GameEngineI<R>*)window->associatedGameEngine)->getActiveScreen()).updateAspectRatio(window);
    }
}