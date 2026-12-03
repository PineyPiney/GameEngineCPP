#pragma once

#include "InputTopology.h"

namespace pge {
	struct RenderShaderParameters {
		const InputTopology& topology = InputTopology::TRIANGLES;
	};
}