#pragma once

#include "Game2D.h"
//#include "../../GameEngine/objects/util/shapes/SquareShape.h"
#include "../../util/maths/maths.h"
#include "../../objects/components/rendering/ColourRendererComponent.h"
#include "../../objects/components/rendering/TextureComponent.h"
#include "../../resources/textures/TextureLoader.h"
#include "../../window/WindowedGameEngine.h"

pge::Game2D::Game2D(WindowedGameEngineI* gameEngine) : WindowGameLogic<Game2DRenderer>(gameEngine, Game2DRenderer((WindowedGameEngine<DefaultWindowGameRenderer>*) gameEngine, "Game2D", [](Window* window) { return new OrthographicCamera(window); })) {
    o = new GameObject("Colour Square");
    auto c = new ColourRendererComponent(*o, glm::vec4(0.0f, 0.0f, 1.0f, 1.0f));
    o->addComponent(c);
    o->setPosition(glm::vec3(-3.0, -1.0, 0.0));
    o->setScale(glm::vec3(2.0, 1.0, 1.0));
}

pge::Game2D::~Game2D() {
    for (auto cursor : standardCursors) delete cursor;
}

void pge::Game2D::addObjects() {

    add(o);

    GameObject* textured = new GameObject("Textured");
    Texture2D* texture = TextureLoader::operator[](ResourceKey("editor/box"));
    int width = texture->getWidth();
    TextureComponent* t = new TextureComponent(*textured, texture, TextureComponent::shader3D.fetch(), Mesh::cornerCubeMesh);
    textured->addComponent(t);
    textured->setPosition(glm::vec3(1.0, 1.0, 0.0));
    textured->setRotation(glm::quat(glm::vec3(0.7, 0.7, .7)));
    textured->setScale(glm::vec3(5.0, 2.0, 1.0));

    add(textured);
    //add(texture);
    //add(model1);
    //add(model2);
    //add(snake);
    //
    //add(button);
    //add(textField);
    //add(slider);
    //add(list);
    //
    //add(b);
    //add(cursorSquare);
}

void pge::Game2D::init() {
    WindowGameLogic::init();
    //text.init();
    //testText.init();
    //
    //gameText.transform.setPosition(glm::vec3(0, 2, 0));
    //
    //gameText.init();
    //siGameText.init();
    ////        video.init()
    ////        video.play()
    ////        video.video.loop = true
    //
    //model1.setAnimation("Wipe Nose");
    //model2.setAnimation("Magic Trick");
    //model1.translate(Vec2(2, -3));
    //model2.translate(Vec2(3, -4));
    //snake.translate(Vec2(-2, -5));
}

void pge::Game2D::render(double tickDelta) {
    renderer.render(this, tickDelta);

    drawScene(tickDelta);

    float speed = 10 * (float) Timer::frameDelta;
    glm::vec2 travel(0, 0);

    if (pressedKeys.find('W') != pressedKeys.end()) travel += glm::vec2(0, speed);
    if (pressedKeys.find('S') != pressedKeys.end()) travel -= glm::vec2(0, speed);
    if (pressedKeys.find('A') != pressedKeys.end()) travel -= glm::vec2(speed, 0);
    if (pressedKeys.find('D') != pressedKeys.end()) travel += glm::vec2(speed, 0);

    if (travel != glm::vec2(0)) {
        renderer.getCamera()->translate(travel);
        //updateText(gameEngine->window->input.mouse.getCursor());
    }
}

void pge::Game2D::onCursorMove(const CursorPosition& cursorPos, const CursorPosition& cursorDelta) {
    WindowGameLogic::onCursorMove(cursorPos, cursorDelta);
    //updateText(cursorPos);
    //
    //cursorSquare.origin = cursorPos;
    //
    //auto a = gameEngine->window->getAspectRatio();
    //auto r = cursorSquare.rotation;
    //auto m = cursorSquare.getModel();
    //auto l1 = m[0, 0] / cos(r);
    //auto l2 = m[1, 1] / cos(r);
    //auto cursorRect = Rect2D(cursorSquare.getOrigin() - (Vec2(0.05f).rotate(-r) * Vec2(1, a)), l1, l2, r);
    //cursorSquare.colour = if (cursorRect intersects bc) Vec4(0, 1, 0, 0.5) else Vec4(0, 0, 1, 0.5);

    //        val cursorRect = Rect2D(camera.screenToWorld(cursorSquare.origin), 0.5f, 0.5f, cursorSquare.rotation)
    //        val otherRect = Rect2D(model1.model.collisionBox.originWithParent(model1), model1.model.collisionBox.worldScale, model1.rotation)
    //        cursorSquare.colour = if(cursorRect intersects otherRect) Vec4(0, 1, 0, 0.5) else Vec4(0, 0, 1, 0.5)

}

int pge::Game2D::onInput(const InputState& state, int action) {
    if (WindowGameLogic::onInput(state, action) == -1) return -1;

    if (action == 1) {
        auto window = getWindowEngine()->getWindow();
        if (state.i() == GLFW_KEY_ESCAPE) {
            window->setShouldClose(true);
            return -1;
        }
        switch (state.c()) {
        case 'F': toggleFullscreen(); return -1;
        case 'C': window->getInputs().getInput<MouseInput>()->setCursorAt(glm::vec2(0.75f)); return -1;
        case 'Z': {
            auto vidMode = window->getVidMode();
            window->setSize(glm::vec2(vidMode->getWidth(), vidMode->getHeight())); return -1;
            delete vidMode;
        }
        }
    }

    return action;
}
void pge::Game2D::onSecondary(const Window* window, int action, uint8_t mods) {
    WindowGameLogic::onSecondary(window, action, mods);
}


void pge::Game2D::update(float interval, Inputs& input) {
    WindowGameLogic::update(interval, input);
}

void pge::Game2D::updateText(const glm::vec2& cursorPos) {
    
}

void pge::Game2D::updateAspectRatio(const Window* window) {
    WindowGameLogic::updateAspectRatio(window);
}

void pge::Game2D::cleanUp() {
    WindowGameLogic::cleanUp();
}

//pge::Audio pge::Game2D::getAudio() const {
//    
//}

void pge::Game2D::drawScene(double tickDelta) {
    //gameText.render(renderer.view, renderer.projection, tickDelta);
    //siGameText.render(renderer.view, renderer.projection, tickDelta);
    //
    //drawHUD();
    //
    //Ray ray = camera.getRay();
    //val up = Vec3(Vec2.fromAngle(model1.rotation, model1.model.collisionBox.size.y));
    //val right = Vec3((Vec2.fromAngle(model1.rotation + PI.f / 2, model1.model.collisionBox.size.x)));
    //val model1Rect = Rect3D(Vec3(model1.model.collisionBox.originWithParent(model1)), up, right);
    //val point = model1Rect.intersectedBy(ray).getOrNull(0);
    //
    //if (point != null) {
    //    val t = Timer.getCurrentTime();
    //    val passes = model1Rect containsPoint point;
    //    val dt = Timer.getCurrentTime() - t;
    //    if (passes) {
    //        val pA = (Vec2(point) - model1.position).angle();
    //        val a = (model1.rotation - pA).wrap(-PI.f, PI.f);
    //        model1.rotate(a.sign * 0.05f);
    //
    //        window.setCursor(customCursor);
    //    }
    //}
}
