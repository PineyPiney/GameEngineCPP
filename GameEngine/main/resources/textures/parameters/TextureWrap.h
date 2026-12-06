#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	struct TextureWrap : public GraphicsEnum {

		std::string name;
		int opengl;
		int vulkan;

		TextureWrap(const TextureWrap& other) = delete;
		void operator=(TextureWrap& other) = delete;
		bool operator==(const TextureWrap& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const TextureWrap REPEAT;
		static const TextureWrap MIRRORED_REPEAT;
		static const TextureWrap CLAMP_TO_EDGE;
		static const TextureWrap CLAMP_TO_BORDER;
		static const TextureWrap MIRROR_CLAMP_TO_EDGE;
		static const TextureWrap* all[5];

	private:
		TextureWrap(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
