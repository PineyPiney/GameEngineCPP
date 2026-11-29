#pragma once

#include "RenderShader.h"
#include "../ResourcesLoader.h"

void pge::RenderShader::initDefaultShader(ResourcesLoader& loader) {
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

	ShaderModule* vertex = loader.factory->createShaderModule("missing_vertex", ShaderStage::VERTEX);
	loader.factory->updateShaderModule(vertex, vS);
	ShaderModule* fragment = loader.factory->createShaderModule("missing_fragment", ShaderStage::FRAGMENT);
	loader.factory->updateShaderModule(fragment, fS);
	missing = loader.factory->createRenderShader(ResourceKey("missing"), vertex, fragment, {}, RenderShaderParameters());
	// TODO("Push to DeletionQueue")
}