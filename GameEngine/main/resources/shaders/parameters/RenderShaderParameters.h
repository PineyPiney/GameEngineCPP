#pragma once

#include "InputTopology.h"
#include "PolygonMode.h"
#include "CullMode.h"
#include "CompareOp.h"
#include "Blending.h"

namespace pge {
	struct RenderShaderParameters {
		const InputTopology& topology = InputTopology::TRIANGLES;
		const PolygonMode& fillMode = PolygonMode::FILL;
		const CullMode& cullMode = CullMode::BACK;
		const CompareOp* depthOp = &CompareOp::GEQUAL;
		const Blending blending;
		bool blend = true;
		int tesselation = -1;
		int multisampling = 1;
	};
}