#pragma once

#include <functional>

#include "util/GraphicsEnum.h"
#include "objects/Initialisable.h"

namespace pge {

	using EnumGetter = std::function<int(GraphicsEnum)>;
	class RenderingApi : public Initialisable {
	public:
		RenderingApi(EnumGetter getEnum);

		EnumGetter getEnum;

		virtual bool invertY() = 0;
		virtual float minDepth() = 0;
	};
}