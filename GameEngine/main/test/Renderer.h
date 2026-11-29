#pragma once

#include "../rendering/BufferedGameRenderer.h"
#include "../window/WindowGameLogic.h"
#include "../rendering/cameras/OrthographicCamera.h"

namespace pge {


    class Renderer : public BufferedGameRenderer {
    public:
        Renderer(Window* window, OrthographicCamera camera);

        OrthographicCamera camera;

        const glm::mat4* getView() const override;
        const glm::mat4* getProjection() const override;
        const glm::mat4* getGuiProjection() const override;

        virtual void init() override;

        virtual void render(void* game, double tickDelta) override;

        virtual CameraI& getCamera() const override;

        RenderShader* screenShader;
        Uniforms screenUniforms;

    private:
        glm::mat4 view = glm::mat4(1);
        glm::mat4 projection = glm::mat4(1);
        glm::mat4 guiProjection = glm::mat4(1);
    };
}