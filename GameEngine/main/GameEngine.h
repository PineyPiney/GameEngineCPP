#pragma once

#include <chrono>
#include <thread>

#include "GameEngineI.h"
#include "util/DeletionQueue.h"

namespace pge {

	template<typename R>
	class GameEngine : public GameEngineI<R>{

	private:
		double frameTime;
		double accumulator;

		DeletionQueue deletion;
		pge::ResourcesLoader resourcesLoader;

	protected:
		float interval;

	public:

		GameEngine(pge::ResourcesLoader resourcesLoader) : resourcesLoader(resourcesLoader), frameTime(1.0), accumulator(0.0), interval(1.0) {}

		~GameEngine() {

			for (auto source : resourcesLoader.sources) delete source;
			delete resourcesLoader.factory;
		}

		pge::ResourcesLoader& getResourcesLoader() override;

		virtual void run() override;
		virtual void loadResources() override {
			resourcesLoader.loadResources();
		}
		virtual void init() override {
			DeletionQueue::setGlobal(&deletion);
			this->timer.init();
			resourcesLoader.loadInitialResources();
			loadResources();
			this->setLogic();
			this->getActiveScreen().init();
			interval = (float)1 / this->TARGET_UPS;
		}
		virtual void gameLoop() override;
		virtual void update(float interval) override;
		virtual void sync() override;
		virtual void cleanUp() override;
	};


	template<typename R>
	pge::ResourcesLoader& pge::GameEngine<R>::getResourcesLoader() {
		return resourcesLoader;
	}

	template<typename R>
	void pge::GameEngine<R>::run() {
		init();
		while (this->shouldRun()) gameLoop();
		cleanUp();
	}

	//template<typename R>
	//void pge::GameEngine<R>::init() {
	//}

	template<typename R>
	void pge::GameEngine<R>::gameLoop() {
		// elapsed time is the time since this function was last called
		frameTime = this->timer.tickFrame();

		// accumulator adds up elapsed time
		accumulator += frameTime;

		// Once the accumulator exceeds the interval, the game is updated
		// and the accumulator reduces by interval amount.
		// Advantage of doing it this way is that if there is lag, then the game will catch up with itself
		while (accumulator >= interval) {
			update(interval);
			accumulator -= interval;
		}

		this->input();

		// Render screen regardless of the accumulator 
		this->render(accumulator / interval);
	}

	template<typename R>
	void pge::GameEngine<R>::update(float interval) {
		this->timer.tick();
	}

	template<typename R>
	void pge::GameEngine<R>::sync() {
		double loopSlot = (double)1 / this->TARGET_FPS;
		double endTime = Timer::frameTime + loopSlot;
		while (Timer::getCurrentTime() < endTime) {
			std::this_thread::sleep_for(std::chrono::microseconds(100));
		}
	}

	template<typename R>
	void pge::GameEngine<R>::cleanUp() {
		getResourcesLoader().cleanUp();
		this->getActiveScreen().cleanUp();
		deletion.flush();
	}
}