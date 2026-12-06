#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	struct BlendFactor : public GraphicsEnum {

		std::string name;
		int opengl;
		int vulkan;

		BlendFactor(const BlendFactor& other) = delete;
		void operator=(BlendFactor& other) = delete;
		bool operator==(const BlendFactor& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const BlendFactor ZERO;
		static const BlendFactor ONE;
		static const BlendFactor SRC_COLOR;
		static const BlendFactor ONE_MINUS_SRC_COLOR;
		static const BlendFactor SRC_ALPHA;
		static const BlendFactor ONE_MINUS_SRC_ALPHA;
		static const BlendFactor DST_COLOR;
		static const BlendFactor ONE_MINUS_DST_COLOR;
		static const BlendFactor DST_ALPHA;
		static const BlendFactor ONE_MINUS_DST_ALPHA;
		static const BlendFactor* all[10];

	private:
		BlendFactor(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
