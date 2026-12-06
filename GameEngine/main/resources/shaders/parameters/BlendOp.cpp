#pragma once

#include<glad/glad.h>
#include <vulkan/vulkan_core.h>

#include "BlendOp.h"

namespace pge {
	const BlendOp BlendOp::ADD("ADD", GL_FUNC_ADD, VK_BLEND_OP_ADD);
	const BlendOp BlendOp::SUBTRACT("SUBTRACT", GL_FUNC_SUBTRACT, VK_BLEND_OP_SUBTRACT);
	const BlendOp BlendOp::REVERSE_SUBTRACT("REVERSE_SUBTRACT", GL_FUNC_REVERSE_SUBTRACT, VK_BLEND_OP_REVERSE_SUBTRACT);
	const BlendOp BlendOp::MIN("MIN", GL_MIN, VK_BLEND_OP_MIN);
	const BlendOp BlendOp::MAX("MAX", GL_MAX, VK_BLEND_OP_MAX);
	const BlendOp* BlendOp::all[5] = {
		&ADD,
		&SUBTRACT,
		&REVERSE_SUBTRACT,
		&MIN,
		&MAX,
	};
}