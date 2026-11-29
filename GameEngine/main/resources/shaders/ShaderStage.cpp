#include "ShaderStage.h"

namespace pge {

	ShaderStage::ShaderStage(const std::string name, int opengl, int vulkan, int shaderc, bool graphics, bool compute) : name(name), opengl(opengl), vulkan(vulkan), shaderc(shaderc),
		isGraphics(graphics), isCompute(compute) {
	}


	const std::string ShaderStage::getName() const { return name; }
	int ShaderStage::getOpengl() const { return opengl; }
	int ShaderStage::getVulkan() const { return vulkan; }

	const ShaderStage ShaderStage::VERTEX("VERTEX", GL_VERTEX_SHADER, VK_SHADER_STAGE_VERTEX_BIT, shaderc_vertex_shader, true, false);
	const ShaderStage ShaderStage::FRAGMENT("FRAGMENT", GL_FRAGMENT_SHADER, VK_SHADER_STAGE_FRAGMENT_BIT, shaderc_fragment_shader, true, false);
	const ShaderStage ShaderStage::TESS_CTRL("TESS_CTRL", GL_TESS_CONTROL_SHADER, VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT, shaderc_tess_control_shader, true, false);
	const ShaderStage ShaderStage::TESS_EVAL("TESS_EVAL", GL_TESS_EVALUATION_SHADER, VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT, shaderc_tess_evaluation_shader, true, false);
	const ShaderStage ShaderStage::GEOMETRY("GEOMETRY", GL_GEOMETRY_SHADER, VK_SHADER_STAGE_GEOMETRY_BIT, shaderc_geometry_shader, true, false);
	const ShaderStage ShaderStage::COMPUTE("COMPUTE", GL_COMPUTE_SHADER, VK_SHADER_STAGE_COMPUTE_BIT, shaderc_compute_shader, false, true);
}