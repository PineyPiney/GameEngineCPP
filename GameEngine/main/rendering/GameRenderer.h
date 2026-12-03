#pragma once

#include <list>
#include <functional>
#include <algorithm>

#include <glm/gtx/norm.hpp>

#include "Renderer.h"
#include "../GameLogicI.h"
#include "../objects/components/rendering/RenderedComponent.h"

namespace pge {
	class GameRenderer : public Renderer {
	public:
		virtual void render(void* game, double tickDelta) = 0;


		template<typename R>
		void renderLayer(int layer, void* game, double tickDelta) {
			GameLogicI<R>* logic = (GameLogicI<R>*) game;
			renderLayer<float>(logic->getGameObjects()[layer], tickDelta, [this](GameObject* obj) { return -glm::length2(obj->getTransformComponent()->getWorldPosition() - this->getViewPos()); });
		}

		template<typename C, typename R>
		void renderLayer(int layer, void* game, double tickDelta, const std::function<C(GameObject*)>& sort) {
			GameLogicI<R>* logic = (GameLogicI<R>*) game;
			renderLayer<C>(logic->getGameObjects()[layer], tickDelta, sort);
		}

		template<typename C>
		void renderLayer(std::list<GameObject*>& layer, double tickDelta, const std::function<C(GameObject*)>& sort) {
			std::vector<GameObject*> layerObjects;
			for (auto object : layer) object->catchRenderingComponents(layerObjects);
			std::sort(layerObjects.begin(), layerObjects.end(), [sort](GameObject* left, GameObject* right) { return sort(left) < sort(right); });

			for (auto obj : layerObjects) renderObject(obj, tickDelta);
		}

		void renderObject(GameObject* obj, double tickDelta) {
			std::list<RenderedComponent*> renderedComponents = {};
			for (auto c : obj->getComponents()) {
				if (auto renderComp = dynamic_cast<RenderedComponent*>(c)) renderedComponents.push_back(renderComp);
			}
			if (!renderedComponents.empty()) {
				//for (auto& c : o.components.filterIsInstance<PreRenderComponent>()) c.preRender(tickDelta)
				for (auto c : renderedComponents) c->render(this, tickDelta);
			}
		}
	};
}
