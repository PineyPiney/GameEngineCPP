//do you have a hernia
#pragma once

//#include <spdlog/spdlog.h>

#include "Timer.h"
#include "resources/ResourcesLoader.h"
#include "util/Logger.h"
#include "GameLogicI.h"

namespace pge{

    template<typename R>
    class GameEngineI {
    public:

        virtual ResourcesLoader& getResourcesLoader() const = 0;

        Timer timer = Timer();

        int TARGET_FPS;
        int TARGET_UPS;

        virtual GameLogicI<R>& getActiveScreen() = 0;

        virtual void run() = 0;
        virtual void init() = 0;
        virtual void loadResources() = 0;
        virtual void setLogic() {};
        virtual void gameLoop() = 0;
        virtual void update(float interval) = 0;
        virtual void render(double tickDelta) = 0;
        virtual void input() = 0;
        virtual void sync() = 0;
        virtual void cleanUp() = 0;
        virtual bool shouldRun() = 0;

        static std::string defaultFont;
    };

    template<typename R>
    std::string GameEngineI<R>::defaultFont = "";
}

