#pragma once

#include<glad/glad.h>
#include <vulkan/vulkan_core.h>

#include "CullMode.h"

namespace pge {
	const CullMode CullMode::NONE("NONE", -1, VK_CULL_MODE_NONE);
	const CullMode CullMode::FRONT("FRONT", GL_FRONT, VK_CULL_MODE_FRONT_BIT);
	const CullMode CullMode::BACK("BACK", GL_BACK, VK_CULL_MODE_BACK_BIT);
	const CullMode CullMode::FRONT_AND_BACK("FRONT_AND_BACK", GL_FRONT_AND_BACK, VK_CULL_MODE_FRONT_AND_BACK);
	const CullMode* CullMode::all[4] = { &NONE, &FRONT, &BACK, &FRONT_AND_BACK };
}