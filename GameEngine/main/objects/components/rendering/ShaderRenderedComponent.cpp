#pragma once

#include "ShaderRenderedComponent.h"
#include "../../GameObject.h"

pge::ShaderRenderedComponent::ShaderRenderedComponent(GameObject& parent, RenderShader* shader) : RenderedComponent(parent), shadun(ShadUn<RenderShader>(shader, [=]() { setUniforms(); })) {

}

void pge::ShaderRenderedComponent::init() {
	Component::init();
	setUniforms();
}

pge::RenderShader* pge::ShaderRenderedComponent::getShader() const {
	return shadun.getShader();
}

void pge::ShaderRenderedComponent::setShader(RenderShader* shader) {
	shadun.setShader(shader);
}

pge::Uniforms& pge::ShaderRenderedComponent::getUniforms() {
	return shadun.getUniforms();
}

void pge::ShaderRenderedComponent::setUniforms() {

	const RenderShader* shader = getShader();
	Uniforms& uniforms = getUniforms();
	if (shader->hasView()) uniforms.setMat4UniformR("view", &Renderer::getViewPtr);
	if (shader->hasProj()) uniforms.setMat4UniformR("projection", &Renderer::getProjectionPtr);
	if (shader->hasGUI()) uniforms.setMat4UniformR("guiProjection", &Renderer::getGuiProjectionPtr);
	//if (shader.hasPort()) uniforms.setVec2iUniformR("viewport", &Renderer::getViewportSize);
	//if (shader.hasPos()) uniforms.setVec3UniformR("viewPos", &Renderer::getViewPos);
	uniforms.setMat4Uniform("model", [this]() { return &this->getParent().getWorldModel(); });
}