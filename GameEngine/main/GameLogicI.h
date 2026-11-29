#pragma once

#include "objects/ObjectCollection.h"
#include "rendering/RendererI.h"
#include "rendering/cameras/CameraI.h"
#include "util/input/Inputs.h"

namespace pge {

    template<typename R>
    class GameEngineI;

    template<typename R>
    class GameLogicI {
    public:

        GameLogicI(GameEngineI<R>* gameEngine, R renderer);

        GameEngineI<R>* gameEngine;
        R renderer;

        virtual R& getRenderer() const = 0;
        virtual ObjectCollection& getGameObjects() const = 0;

        virtual void init() = 0;

        virtual void open() = 0;

        virtual void render(const double tickDelta) = 0;

        virtual void update(float interval, Inputs& input) = 0;

        virtual void add(GameObject* o) = 0;
        
        virtual void remove(GameObject* o) = 0;

        virtual void cleanUp() = 0;
    };

    template<typename R>
    GameLogicI<R>::GameLogicI(GameEngineI<R>* gameEngine, R renderer) : gameEngine(gameEngine), renderer(renderer) {}
}

typedef pge::GameLogicI<pge::RendererI> game;
