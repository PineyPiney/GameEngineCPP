#pragma once

#include "RenderShader.h"
#include "../ResourceFactory.h"
#include "../../util/DeletionQueue.h"

void pge::RenderShader::initDefaultShader(ResourceFactory* factory) {
	std::string vS = "#version 330 core\n"
		"layout (location = 0) in vec2 aPos;\n"
		"\n"
		"void main(){\n"
		"\tgl_Position = vec4(aPos, 0.0, 1.0);\n"
		"}";
	std::string fS = "#version 330 core\n"
		"\n"
		"out vec4 FragColour;\n"
		"\n"
		"void main(){\n"
		"\tFragColour = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
		"}";

	ShaderModule* vertex = factory->createShaderModule("missing_vertex", ShaderStage::VERTEX);
	factory->updateShaderModule(vertex, vS);
	ShaderModule* fragment = factory->createShaderModule("missing_fragment", ShaderStage::FRAGMENT);
	factory->updateShaderModule(fragment, fS);
	missing = factory->createRenderShader(ResourceKey("missing"), vertex, fragment, {}, RenderShaderParameters());
	DeletionQueue::getGlobal()->pushMalloced(vertex).pushMalloced(fragment).pushMalloced(missing);
}