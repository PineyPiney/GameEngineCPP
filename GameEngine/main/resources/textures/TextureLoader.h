#pragma once

#include <string>
#include <vector>
#include <map>

#include "Texture2D.h"
#include "parameters/TextureParameters.h"

#include "../../objects/Deletable.h"

namespace pge {

	class ResourceFactory;

	class TextureLoader : public Deletable {

		std::map<std::string, TextureParameters> flags;
		std::map<ResourceKey, Texture2D*> map;

	public:


		unsigned char* readTextureData(std::istream& stream, int* width, int* height, int* numChannels, bool flip = true, int desiredChannels = 0);

		void loadParameters(const std::string& fileName, std::istream& stream);
		void loadTexture(const std::string& fileName, std::istream& stream, ResourceFactory* factory);

		static inline const std::vector<std::string> fileTypes = { "png", "jpg", "jpeg", "tga", "bmp", "hdr" };
		static TextureLoader INSTANCE;

		static inline Texture2D* operator[](const ResourceKey& key) {
			return INSTANCE.map.contains(key) ? INSTANCE.map[key] : Texture2D::missing;
		}

		static inline const TextureFormat& stbiFormatFromChannels(int numChannels) {
			switch (numChannels) {
			case 4: return TextureFormat::RGBA8;
			case 3: return TextureFormat::RGB8;
			case 1: return TextureFormat::R8;
			case 2: return TextureFormat::RG8;
			default: return TextureFormat::RGBA8;
			}
		}

		void del() override {
			for (auto& [key, texture] : map) {
				texture->del();
				delete texture;
			}
			map.clear();
		}
	};
}