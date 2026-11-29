#pragma once

#include "../GameLogic.h"
#include "../rendering/WindowRendererI.h"
#include "../util/input/InputState.h"
#include "WindowedGameEngineI.h"

namespace pge {

    template<typename R>
    class WindowGameLogic : public GameLogic<R> {
    public:

        WindowGameLogic(WindowedGameEngineI* gameEngine, R renderer);

        virtual void onCursorMove(const CursorPosition& cursorPos, const CursorPosition& cursorDelta);

        virtual int onScroll(const glm::vec2& scrollDelta);

        virtual int onInput(const InputState& state, int action);

        virtual int onType(char chr);



        virtual void onPrimary(const Window* window, int action, uint8_t mods);
        virtual void onSecondary(const Window* window, int action, uint8_t mods);

        virtual void setFullscreen(const Monitor* monitor);

        virtual void toggleFullscreen();

        virtual void updateAspectRatio(const Window* window);

        WindowedGameEngineI* getWindowEngine();
        Window* getWindow();
        WindowRendererI& getWindowRenderer();
    };

    template<typename R>
    WindowGameLogic<R>::WindowGameLogic(WindowedGameEngineI* gameEngine, R renderer) : GameLogic<R>((GameEngineI<R>*) gameEngine, renderer) {

    }

    template<typename R>
    void pge::WindowGameLogic<R>::onCursorMove(const CursorPosition& cursorPos, const CursorPosition& cursorDelta) {
        //Ray ray = getWindowRenderer().getCamera().getRay();
        //for (auto& item : gameObjects.getAllInteractables()) {
        //    item.hover = item.checkHover(ray, cursorPos);
        //    if (item.shouldUpdate()) item.onCursorMove(*this, cursorPos, cursorDelta, ray);
        //}
    }

    template<typename R>
    int pge::WindowGameLogic<R>::onScroll(const glm::vec2& scrollDelta) {
        //for (auto& item : gameObjects.getAllInteractables()) {
        //    if (item.shouldUpdate()) {
        //        if (item.onScroll(*this, scrollDelta) == Interactable::INTERRUPT) return Interactable::INTERRUPT;
        //    }
        //}
        return 0;
    }

    template<typename R>
    int pge::WindowGameLogic<R>::onInput(const InputState& state, int action) {
        const pge::WindowedGameEngineI* engine = getWindowEngine();
        auto mousePos = engine->getWindow()->getInputs().getInput<MouseInput>()->getLastPos();
        //for (auto& item : gameObjects.getAllInteractables()) {
        //    if (item.shouldUpdate()) {
        //        if (item.onInput(*this, state, action, mousePos) == Interactable::INTERRUPT) return Interactable::INTERRUPT;
        //    }
        //}
        if (state.controlType == pge::ControlType::MOUSE) {
            switch (state.key) {
            case 0: {
                onPrimary(engine->getWindow(), action, state.mods);
                break;
            }
            case 1: {
                onSecondary(engine->getWindow(), action, state.mods);
                break;
            }
            }
        }
        return action;
    }

    template<typename R>
    int pge::WindowGameLogic<R>::onType(char chr) {
        //for (auto& item : gameObjects.getAllInteractables()) {
        //    if (item.shouldUpdate()) {
        //        if (item.onType(*this, chr) == Interactable::INTERRUPT) return Interactable::INTERRUPT;
        //    }
        //}
        return 0;
    }



    template<typename R>
    void pge::WindowGameLogic<R>::onPrimary(const Window* window, int action, uint8_t mods) {}
    template<typename R>
    void pge::WindowGameLogic<R>::onSecondary(const Window* window, int action, uint8_t mods) {}

    template<typename R>
    void pge::WindowGameLogic<R>::setFullscreen(const Monitor* monitor) {
        getWindowEngine()->getWindow()->setMonitor(*monitor);
    }

    template<typename R>
    void pge::WindowGameLogic<R>::toggleFullscreen() {
        getWindow()->setFullscreen(!getWindow()->fullscreen());
    }

    template<typename R>
    void pge::WindowGameLogic<R>::updateAspectRatio(const Window* window) {
        //renderer->updateAspectRatio(window, gameObjects);
        //auto dl = filterInstance<Initialisable, Drawable>(&gameObjects.getAllObjects());
        //for (auto d : dl) {
        //    d->updateAspectRatio(window);
        //}
    }

    template<typename R>
    pge::WindowedGameEngineI* pge::WindowGameLogic<R>::getWindowEngine() {
        return (pge::WindowedGameEngineI*)this->gameEngine;
    }

    template<typename R>
    pge::Window* pge::WindowGameLogic<R>::getWindow() {
        return this->getWindowEngine()->getWindow();
    }
}