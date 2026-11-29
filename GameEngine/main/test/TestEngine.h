#pragma once


#include "../util/GLFunc.h"
#include "../window/WindowedGameEngine.h"
#include "Renderer.h"

namespace pge {
    template <typename G>
    class TestEngine : public WindowedGameEngine<Renderer> {

    private:

        Window* window;
        std::function<G*(WindowedGameEngineI*)> screenFunc;
        G* screen;

    public:
        
        TestEngine(Window* window, pge::ResourcesLoader& resourcesLoader, std::function<G*(WindowedGameEngineI*)>);

        ~TestEngine() {
            delete screen;
        }

        virtual void init() override;
        virtual GameLogicI<Renderer>& getActiveScreen() override;
        Window* getWindow() const override;

        void setLogic() override {
            screen = screenFunc(this);
        }
    };

    template<typename G>
    pge::TestEngine<G>::TestEngine(Window* window, ResourcesLoader& resourcesLoader, std::function<G*(WindowedGameEngineI*)> screen) : WindowedGameEngine(resourcesLoader), window(window), screenFunc(screen) {
        GameEngine::TARGET_FPS = 1000;
        GameEngine::TARGET_UPS = 20;

        getWindow()->associatedGameEngine = this;
        defaultFont = "SemiSlab";

        // Create all the fonts
        //FontLoader.INSTANCE.loadFontFromTexture("Large Font.png", resourcesLoader, 128, 256, 0.03125f);
        //FontLoader.INSTANCE.loadFontFromTTF("SemiSlab.ttf", resourcesLoader, res = 200);
    }

    template<typename G>
    void pge::TestEngine<G>::init() {
        WindowedGameEngine::init();
        multiSample(true);
        glm::vec4 colour = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
        clearColour(colour);
    }

    template<typename G>
    pge::GameLogicI<pge::Renderer>& pge::TestEngine<G>::getActiveScreen() {
        return *screen;
    }

    template<typename G>
    pge::Window* pge::TestEngine<G>::getWindow() const {
        return window;
    }
}