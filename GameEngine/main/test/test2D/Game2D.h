#pragma once

#include <set>

#include <GLFW/glfw3.h>

#include "../../rendering/DefaultWindowGameRenderer.h"

//#include "../../GameEngine/GameEngine/objects/game_objects/objects_2D/AnimatedObject2D.h"
//#include "../../GameEngine/GameEngine/objects/game_objects/objects_2D/ColourSquare.h"
//#include "../../GameEngine/GameEngine/objects/game_objects/objects_2D/ModelledGameObject2D.h"
//#include "../../GameEngine/GameEngine/objects/game_objects/objects_2D/SimpleTexturedGameObject2D.h"
//
//#include "../../GameEngine/GameEngine/objects/menu_items/ActionTextField.h"
//#include "../../GameEngine/GameEngine/objects/menu_items/TextButton.h"
//#include "../../GameEngine/GameEngine/objects/menu_items/scroll_lists/BasicScrollList.h"
//#include "../../GameEngine/GameEngine/objects/menu_items/slider/ColourSlider.h"
//
//#include "../../GameEngine/GameEngine/objects/text/SizedGameText.h"
//#include "../../GameEngine/GameEngine/objects/text/StretchyGameText.h"
//
#include "../../rendering/cameras/OrthographicCamera.h"
//#include "../../GameEngine/GameEngine/resources/models/ModelLoader.h"
//#include "../../GameEngine/GameEngine/resources/audio/Audio.h"
//#include "../../GameEngine/GameEngine/util/maths/shapes/Rect2D.h"
#include "../../window/WindowGameLogic.h"

#include <GLFW/glfw3.h>

namespace pge {

	using Game2DRenderer = DefaultWindowGameRenderer;

	class Game2D : public WindowGameLogic<Game2DRenderer> {
	public:
		Game2D(WindowedGameEngineI* gameEngine);

		~Game2D();

		Cursor* standardCursors[4] = { this->getWindow()->createSystemCursor(SystemCursor::RESIZE_EW), this->getWindow()->createSystemCursor(SystemCursor::CROSSHAIR), this->getWindow()->createSystemCursor(SystemCursor::POINTING_HAND), this->getWindow()->createSystemCursor(SystemCursor::IBEAM) };
		Cursor* customCursor = standardCursors[0]; // *gameEngine, "textures/cursor.png", glm::ivec2(34, 10));

		GameObject* o;

		virtual void addObjects() override;

		virtual void init() override;

		void render(double tickDelta) override;

		void onCursorMove(const CursorPosition& cursorPos, const CursorPosition& cursorDelta) override;

		int onInput(const InputState& state, int action) override;
		
		void onSecondary(const Window* window, int action, uint8_t mods) override;
		
		
		void update(float interval, Inputs& input) override;

		void updateText(const glm::vec2& cursorPos);

		void updateAspectRatio(const Window* window) override;

		void cleanUp() override;

	private:
		std::set<short> pressedKeys;
		//Audio getAudio() const;
		//
		//MenuItem m;
		//TextButton b;
		//Rect2D bc;
		//ColourSquare cursorSquare;
		//
		//TextButton button;
		//ActionTextField textField;
		//
		//ColourSlider slider;
		//
		//SimpleTexturedGameObject2D texture = SimpleTexturedGameObject2D(Texture::broke);
		//ModelledGameObject2D model1 = ModelledGameObject2D(ModelLoader::getModel(ResourceKey("goblin")), Model::DEBUG_COLLIDER);
		//ModelledGameObject2D model2 = ModelledGameObject2D(ModelLoader::getModel(ResourceKey("goblin")), Model::DEBUG_COLLIDER);
		//
		//SizedStaticText text;
		//StretchyGameText gameText;
		//SizedGameText siGameText;
		//SizedStaticText testText;
		//Text c;
		//
		//BasicScrollList list = BasicScrollList(glm::vec2(-1, 0.4), glm::vec2(0.6), 1, 0.05, gameEngine->window, "Hello", "World");
		//
		////    val video = VideoPlayer(VideoLoader[ResourceKey("ghost"), gameEngine.resourcesLoader], Vec2(0.5, -0.15), Vec2(0.5, 0.3))
		//
		//AnimatedObject2D snake;

		void drawScene(double tickDelta);

	};
}