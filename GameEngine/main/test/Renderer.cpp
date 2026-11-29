#pragma once

#include <Windows.h>

#include "../objects/components/rendering/RenderedComponent.h"
#include "../objects/util/shapes/SquareShape.h"
#include "../util/GLFunc.h"

#include "Renderer.h"

bool l = true;

pge::Renderer::Renderer(Window* window, OrthographicCamera camera) : BufferedGameRenderer(window), camera(camera), screenShader(ShaderLoader::createRenderShader(ResourceKey("menu/screen"), ResourceKey("vertex/frame_buffer"), ResourceKey("fragment/frame_buffer"))), screenUniforms(screenShader->compileUniforms()) {
    
}

const glm::mat4* pge::Renderer::getView() const {
    return &view;
}

const glm::mat4* pge::Renderer::getProjection() const {
    return &projection;
}

const glm::mat4* pge::Renderer::getGuiProjection() const {
    return &guiProjection;
}


void pge::Renderer::init() {
    BufferedGameRenderer::init();
    
    blend(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //screenUniforms.setIntUniform("effects", []() { return 0; });
}

void pge::Renderer::render(void* game, double tickDelta) {

    view = getCamera().getView();
    projection = getCamera().getProjection();


    FrameBuffer::unbind();
    clear();
    depthTest(false);

    std::list<GameObject*> allItems = {};
    auto gameitems = ((pge::GameLogicI<Renderer>*) game)->getGameObjects().getGameItems();
    for (auto& item : *gameitems) {
        auto children = item->allActiveDescendants();
        allItems.splice(allItems.end(), children);
    }
    for (auto& o : allItems) {
        std::list<RenderedComponent*> renderedComponents = {};
        for (auto c : o->components) {
            auto renderComp = dynamic_cast<RenderedComponent*>(c);
            if (renderComp) {
                renderedComponents.push_back(renderComp);
            }
        }
        if (!renderedComponents.empty()) {

            //for (auto& c : o.components.filterIsInstance<PreRenderComponent>()) c.preRender(tickDelta)
            for (auto& c : renderedComponents) c->render(this, tickDelta);
        }
    }

    if (l) {
        buffer.savePNG(directory + "screenshot.png");
        l = false;
    }

    // This draws the buffer onto the screen
    //clear();
    screenShader->setUp(screenUniforms, this);
    //buffer.draw();
    //glClear(GL_DEPTH_BUFFER_BIT);
}

pge::CameraI& pge::Renderer::getCamera() const {
    return (OrthographicCamera&)camera;
}
 