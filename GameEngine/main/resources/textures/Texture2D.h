#pragma once

#include <glm/glm.hpp>

#include "Texture.h"

namespace pge {
	class ResourceFactory;

	class Texture2D : public Texture {
	public:
		glm::ivec2 getSize() const { return glm::ivec2(getWidth(), getHeight()); }
		float getAspectRatio() const { return ((float)getWidth()) / getHeight(); }

		bool savePNG(const std::string& fileName, const TextureFormat& format = TextureFormat::RGBA8);

		inline static Texture2D* missing = NULL;

		static void initDefaultTexture(ResourceFactory* loader);
	};
}