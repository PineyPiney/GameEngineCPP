#pragma once

#include<glad/glad.h>
#include <vulkan/vulkan_core.h>

#include "InputTopology.h"

namespace pge {
	const InputTopology InputTopology::POINTS("POINTS", GL_POINTS, VK_PRIMITIVE_TOPOLOGY_POINT_LIST);
	const InputTopology InputTopology::LINES("LINES", GL_LINES, VK_PRIMITIVE_TOPOLOGY_LINE_LIST);
	const InputTopology InputTopology::LINE_LOOP("LINE_LOOP", GL_LINE_LOOP, -1);
	const InputTopology InputTopology::LINE_STRIP("LINE_STRIP", GL_LINE_STRIP, VK_PRIMITIVE_TOPOLOGY_LINE_STRIP);
	const InputTopology InputTopology::TRIANGLES("TRIANGLES", GL_TRIANGLES, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
	const InputTopology InputTopology::TRIANGLE_STRIP("TRIANGLE_STRIP", GL_TRIANGLE_STRIP, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP);
	const InputTopology InputTopology::TRIANGLE_FAN("TRIANGLE_FAN", GL_TRIANGLE_FAN, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN);
	const InputTopology InputTopology::PATCHES("PATCHES", GL_PATCHES, VK_PRIMITIVE_TOPOLOGY_PATCH_LIST);
}