#pragma once

#include <algorithm>

#include "ChannelFormat.h"
#include "../../util/GraphicsEnum.h"

namespace pge {

	struct TextureFormat : public GraphicsEnum {

		const std::string name;
		int opengl;
		int openglLayout;
		const ChannelFormat& pixelType;
		int vulkan;
		int pixelSize;

		TextureFormat(const TextureFormat& other) = delete;
		void operator=(TextureFormat& other) = delete;
		bool operator==(const TextureFormat& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const TextureFormat R8;
		static const TextureFormat R16;
		static const TextureFormat R8S;
		static const TextureFormat R16S;
		static const TextureFormat R16F;
		static const TextureFormat R32F;

		static const TextureFormat R8I;
		static const TextureFormat R8UI;
		static const TextureFormat R16I;
		static const TextureFormat R16UI;
		static const TextureFormat R32I;
		static const TextureFormat R32UI;

		// RG Formats

		static const TextureFormat RG8;
		static const TextureFormat RG16;
		static const TextureFormat RG8S;
		static const TextureFormat RG16S;
		static const TextureFormat RG16F;
		static const TextureFormat RG32F;

		static const TextureFormat RG8I;
		static const TextureFormat RG8UI;
		static const TextureFormat RG16I;
		static const TextureFormat RG16UI;
		static const TextureFormat RG32I;
		static const TextureFormat RG32UI;

		// RGB Formats

		static const TextureFormat RGB8;
		static const TextureFormat BGR8;
		static const TextureFormat RGB16;
		static const TextureFormat RGB8S;
		static const TextureFormat BGR8S;
		static const TextureFormat RGB16S;
		static const TextureFormat SRGB8;
		static const TextureFormat SBGR8;
		static const TextureFormat RGB16F;
		static const TextureFormat RGB32F;

		static const TextureFormat RGB8I;
		static const TextureFormat RGB8UI;
		static const TextureFormat BGR8I;
		static const TextureFormat BGR8UI;
		static const TextureFormat RGB16I;
		static const TextureFormat RGB16UI;
		static const TextureFormat RGB32I;
		static const TextureFormat RGB32UI;

		static const TextureFormat RGB565;
		static const TextureFormat R11G11B10F;

		// RGBA Formats

		static const TextureFormat RGBA8;
		static const TextureFormat BGRA8;
		static const TextureFormat RGBA16;
		static const TextureFormat RGBA8S;
		static const TextureFormat BGRA8S;
		static const TextureFormat RGBA16S;
		static const TextureFormat SRGBA8;
		static const TextureFormat SBGRA8;
		static const TextureFormat RGBA16F;
		static const TextureFormat RGBA32F;

		static const TextureFormat RGBA8I;
		static const TextureFormat RGBA8UI;
		static const TextureFormat BGRA8I;
		static const TextureFormat BGRA8UI;
		static const TextureFormat RGBA16I;
		static const TextureFormat RGBA16UI;
		static const TextureFormat RGBA32I;
		static const TextureFormat RGBA32UI;

		static const TextureFormat RGBA4;
		static const TextureFormat RGB5_A1;
		static const TextureFormat RGB10A2;
		static const TextureFormat BGR10A2;
		static const TextureFormat RGB10A2UI;


		static const TextureFormat DEPTH16;
		static const TextureFormat DEPTH24;
		static const TextureFormat DEPTH32;
		static const TextureFormat DEPTH32F;

		static const TextureFormat STENCIL8;

		static const TextureFormat DEPTH24_STENCIL8;
		static const TextureFormat DEPTH32F_STENCIL8U;

		static const TextureFormat* all[74];

		static inline const TextureFormat* fromGlConst(int value) {
			auto end = all + 74;
			auto p = std::find_if(all, end, [value](const TextureFormat* format) { return format->opengl == value; });
			return p == end ? NULL : *p;
		}

		private:
			TextureFormat(const std::string& name, int opengl, int openglLayout, const ChannelFormat& pixelType, int vulkan, int pixelSize) : name(name), opengl(opengl), openglLayout(openglLayout), pixelType(pixelType), vulkan(vulkan), pixelSize(pixelSize) {}
	};
}
