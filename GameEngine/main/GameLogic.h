#pragma once

#include <list>

#include "GameLogicI.h"

namespace pge {

    template<typename R>
    class GameLogic : public GameLogicI<R> {
    public:

        GameLogic(GameEngineI<R>* gameEngine, R renderer);

        virtual void init() override;

        // This addObjects function allows adding items and calling init() on them all here in gameLogic, see init()
        virtual void addObjects();

        virtual void open() override;

        virtual void update(float interval, Inputs& input) override;
        
        virtual void add(GameObject* o) override;
        
        virtual void remove(GameObject* o) override;


        R& getRenderer() const override;
        ObjectCollection& getGameObjects() const;

        virtual void cleanUp() override;

    protected:
        ObjectCollection o;
    };

    template<typename R>
    pge::GameLogic<R>::GameLogic(GameEngineI<R>* gameEngine, R renderer) : GameLogicI<R>(gameEngine, renderer), o(ObjectCollection()) {
        
    }

    // In case you were wondering thy "this->" is being used where it isn't neccessary, refer to the below link
    // Now THAT is some major wank
    // https://stackoverflow.com/a/31231896

    template<typename R>
    void pge::GameLogic<R>::init() {
        this->getRenderer().init();
        addObjects();
        auto& map = getGameObjects().map;
        for (auto& [_, list] : map) {
            for (auto& obj : list) obj->init();
        }

    }

    template<typename R>
    void pge::GameLogic<R>::addObjects() {

    }

    template<typename R>
    void pge::GameLogic<R>::open() {
        // Force update everything
        this->getGameObjects().update(0);

        // Reset textures so that the last bound texture isn't carried over
        //Texture::broke.bind();
    }

    template<typename R>
    void pge::GameLogic<R>::update(float interval, Inputs& input) {
        this->getGameObjects().update(interval);
    }

    template<typename R>
    void pge::GameLogic<R>::add(GameObject* o) {
        this->getGameObjects().addObject(o);
    }

    template<typename R>
    void pge::GameLogic<R>::remove(GameObject* o) {
        this->getGameObjects().removeObject(o);
    }

    template<typename R>
    void pge::GameLogic<R>::cleanUp() {
        this->getGameObjects().del();
        this->getRenderer().del();
    }

    template<typename R>
    R& pge::GameLogic<R>::getRenderer() const {
        return (R&) this->renderer;
    }

    template<typename R>
    pge::ObjectCollection& pge::GameLogic<R>::getGameObjects() const {
        return (ObjectCollection&)o;
    }
}