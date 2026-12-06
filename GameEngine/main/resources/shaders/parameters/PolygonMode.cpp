#pragma once

#include<glad/glad.h>
#include <vulkan/vulkan_core.h>

#include "PolygonMode.h"

namespace pge {
	const PolygonMode PolygonMode::POINTS("POINTS", GL_POINT, VK_POLYGON_MODE_POINT);
	const PolygonMode PolygonMode::LINE("LINE", GL_LINE, VK_POLYGON_MODE_LINE);
	const PolygonMode PolygonMode::FILL("FILL", GL_FILL, VK_POLYGON_MODE_FILL);
	const PolygonMode* PolygonMode::all[3] = {
		&POINTS,
		&LINE,
		&FILL,
	};
}