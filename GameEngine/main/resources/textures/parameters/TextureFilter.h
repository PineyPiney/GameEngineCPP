#pragma once

#include <string>


namespace pge {
	struct TextureFilter {

		std::string name;
		int opengl;
		int vulkanImage;
		int vulkanMipmap;

	public:

		TextureFilter(const TextureFilter& other) = delete;
		void operator=(TextureFilter& other) = delete;
		bool operator==(const TextureFilter& other) const { return this == &other; }

		static const TextureFilter LINEAR;
		static const TextureFilter NEAREST;
		static const TextureFilter LINEAR_LINEAR;
		static const TextureFilter NEAREST_LINEAR;
		static const TextureFilter LINEAR_NEAREST;
		static const TextureFilter NEAREST_NEAREST;
		static const TextureFilter* all[6];

	private:
		TextureFilter(const std::string& name, int opengl, int vulkanImage, int vulkanMipmap) : name(name), opengl(opengl), vulkanImage(vulkanImage), vulkanMipmap(vulkanMipmap) {}
	};
}
