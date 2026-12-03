#pragma once


#include "../util/GLFunc.h"
#include "../window/WindowedGameEngine.h"
#include "../rendering/DefaultWindowGameRenderer.h"

#include "../resources/ResourcesLoader.h"
#include "../resources/DirectorySource.h"

#include "../util/SystemValues.h"

namespace pge {
    template <typename G>
    class TestEngine : public WindowedGameEngine<DefaultWindowGameRenderer> {

    private:

        Window* window;
        std::function<G*(TestEngine*)> screenFunc;
        G* screen;

    public:
        
        TestEngine(Window* window, GraphicsApi* graphics, std::function<G*(TestEngine*)> screen) : WindowedGameEngine(graphics, ResourcesLoader(graphics->createResourceFactory(), { { new pge::DirectorySource(directory + "resources") } })), window(window), screenFunc(screen) {
            this->TARGET_FPS = 1000;
            this->TARGET_UPS = 20;

            getWindow()->associatedGameEngine = this;
            this->defaultFont = "SemiSlab";

            // Create all the fonts
            //FontLoader.INSTANCE.loadFontFromTexture("Large Font.png", resourcesLoader, 128, 256, 0.03125f);
            //FontLoader.INSTANCE.loadFontFromTTF("SemiSlab.ttf", resourcesLoader, res = 200);
        }

        ~TestEngine() {
            delete screen;
        }

        virtual void init() override;
        virtual GameLogicI<DefaultWindowGameRenderer>& getActiveScreen() override;
        Window* getWindow() const override;

        void setLogic() override {
            screen = screenFunc(this);
        }
    };

    template<typename G>
    void pge::TestEngine<G>::init() {
        WindowedGameEngine::init();
        multiSample(true);
        glm::vec4 colour = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
        clearColour(colour);
    }

    template<typename G>
    pge::GameLogicI<DefaultWindowGameRenderer>& pge::TestEngine<G>::getActiveScreen() {
        return *screen;
    }

    template<typename G>
    pge::Window* pge::TestEngine<G>::getWindow() const {
        return window;
    }
}