#pragma once

#include<glad/glad.h>
#include <vulkan/vulkan_core.h>

#include "CompareOp.h"

namespace pge {
	const CompareOp CompareOp::NEVER("NEVER", GL_NEVER, VK_COMPARE_OP_NEVER);
	const CompareOp CompareOp::LESS("LESS", GL_LESS, VK_COMPARE_OP_LESS);
	const CompareOp CompareOp::EQUAL("EQUAL", GL_EQUAL, VK_COMPARE_OP_EQUAL);
	const CompareOp CompareOp::LEQUAL("LEQUAL", GL_LEQUAL, VK_COMPARE_OP_LESS_OR_EQUAL);
	const CompareOp CompareOp::GREATER("GREATER", GL_GREATER, VK_COMPARE_OP_GREATER);
	const CompareOp CompareOp::NOTEQUAL("NOTEQUAL", GL_NOTEQUAL, VK_COMPARE_OP_NOT_EQUAL);
	const CompareOp CompareOp::GEQUAL("GEQUAL", GL_GEQUAL, VK_COMPARE_OP_GREATER_OR_EQUAL);
	const CompareOp CompareOp::ALWAYS("ALWAYS", GL_ALWAYS, VK_COMPARE_OP_ALWAYS);
	const CompareOp* CompareOp::all[8] = {
		&NEVER,
		&LESS,
		&EQUAL,
		&LEQUAL,
		&GREATER,
		&NOTEQUAL,
		&GEQUAL,
		&ALWAYS,
	};
}